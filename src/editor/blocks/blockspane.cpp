/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "../editor.h"
#include "../find.h"
#include "../mainwindow.h"
#include "../mainwindow_p.h"
#include "blockscollector.h"
#include "const.h"
#include "linkref.h"
#include "tablecell.h"
#include "utils.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// Qt include.
#include <QApplication>
#include <QDesktopServices>
#include <QDir>
#include <QMenu>
#include <QScopedValueRollback>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpacerItem>
#include <QStackedWidget>
#include <QTextBlock>
#include <QTextDocument>
#include <QThread>
#include <QUndoStack>
#include <QVBoxLayout>

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(const Settings &s,
                       MainWindow *mainWindow,
                       QStringListModel *tocModel,
                       QScrollArea *parent)
    : Block(s,
            false,
            nullptr,
            m_editor,
            nullptr,
            nullptr,
            parent,
            this)
    , m_undoAction(new QAction(QIcon::fromTheme(QStringLiteral("edit-undo"),
                                                QIcon(QStringLiteral(":/res/img/edit-undo.png"))),
                               tr("Undo"),
                               mainWindow))
    , m_redoAction(new QAction(QIcon::fromTheme(QStringLiteral("edit-redo"),
                                                QIcon(QStringLiteral(":/res/img/edit-redo.png"))),
                               tr("Redo"),
                               mainWindow))
    , m_workingThread(new QThread(this))
    , m_mainWindow(mainWindow)
    , m_scroll(parent)
    , m_undo(new QUndoStack(this))
{
    m_undoAction->setShortcut(tr("Ctrl+Z"));
    m_undoAction->setEnabled(false);
    m_mainWindow->addAction(m_undoAction);

    m_redoAction->setShortcut(tr("Ctrl+Shift+Z"));
    m_redoAction->setEnabled(false);
    m_mainWindow->addAction(m_redoAction);

    setContentsMargins(s_margin, s_margin, s_margin, s_margin);

    m_workingThread->start();

    m_editor.m_editorPane = new QWidget(this);
    m_editor.m_editor = new Editor(m_editor.m_editorPane, mainWindow, tocModel, Editor::Mode::Alone);
    m_editor.m_editor->setMinimumHeight(150);
    m_editor.m_find = new Find(mainWindow, m_editor.m_editor, m_editor.m_editorPane);

    m_editor.m_editorPane->setBackgroundRole(QPalette::Base);
    m_editor.m_editorPane->setAutoFillBackground(true);
    auto vb = new QVBoxLayout(m_editor.m_editorPane);
    vb->setContentsMargins(0, 0, 0, 0);
    vb->setSpacing(0);
    vb->addWidget(m_editor.m_editor);
    vb->addWidget(m_editor.m_find);

    m_editor.m_find->hide();
    m_editor.m_editorPane->hide();

    m_editor.m_editor->setFindWidget(m_editor.m_find);
    m_editor.m_editor->showLineNumbers(false);
    m_editor.m_editor->enableAutoSave(false);
    m_editor.m_editor->applySettings(s);
    m_editor.m_editor->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);

    connect(m_editor.m_editor, &Editor::cursorPositionChanged, this, &BlocksPane::initEditMenu);

    auto sp = QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);

    initLayout();

    connect(m_undo, &QUndoStack::canUndoChanged, m_undoAction, &QAction::setEnabled);
    connect(m_undo, &QUndoStack::canRedoChanged, m_redoAction, &QAction::setEnabled);
    connect(m_undoAction, &QAction::triggered, this, &BlocksPane::undo);
    connect(m_redoAction, &QAction::triggered, this, &BlocksPane::redo);
    connect(m_undo, &QUndoStack::canUndoChanged, mainWindow, &MainWindow::setWindowModified);
}

BlocksPane::~BlocksPane()
{
    if (m_standardEditMenu) {
        m_standardEditMenu->deleteLater();
    }

    m_workingThread->quit();
    m_workingThread->wait();
}

void BlocksPane::undo()
{
    setUpdatesEnabled(false);

    if (childrenLayout()) {
        childrenLayout()->setEnabled(false);
    }

    m_undo->undo();

    init();

    if (childrenLayout()) {
        childrenLayout()->setEnabled(true);
        childrenLayout()->activate();
    }

    updateGeometry();
    setUpdatesEnabled(true);
}

void BlocksPane::redo()
{
    setUpdatesEnabled(false);

    if (childrenLayout()) {
        childrenLayout()->setEnabled(false);
    }

    m_undo->redo();

    init();

    if (childrenLayout()) {
        childrenLayout()->setEnabled(true);
        childrenLayout()->activate();
    }

    updateGeometry();
    setUpdatesEnabled(true);
}

const QString &BlocksPane::docName() const
{
    return m_docName;
}

QString BlocksPane::markdownContent() const
{
    return QString();
}

void BlocksPane::init()
{
    setPlugins(m_parser, settings().m_pluginsCfg, true);

    Block::init();

    m_editor.m_editor->applySettings(settings(), true);

    update();
}

void BlocksPane::updateFont(const QFont &f)
{
    Block::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));

    setFont(f);
}

Find *BlocksPane::find() const
{
    return m_editor.m_find;
}

Editor *BlocksPane::editor() const
{
    return m_editor.m_editor;
}

qsizetype BlocksPane::footnotesCount() const
{
    return m_footnotesCount;
}

void BlocksPane::appendFootnote(Block *child)
{
    if (!m_firstFootnote) {
        m_firstFootnote = child;
    }

    ++m_footnotesCount;

    if (m_lastFootnote) {
        insertBlockAt(blockIndex(m_lastFootnote) + 1, child);
    } else {
        appendBlock(child);
    }

    m_lastFootnote = child;
}

Block *BlocksPane::firstFootnote() const
{
    return m_firstFootnote;
}

qsizetype BlocksPane::linkRefsCount() const
{
    return m_linkRefsCount;
}

void BlocksPane::appendLinkRef(Block *child)
{
    ++m_linkRefsCount;

    if (m_lastLinkRef) {
        insertBlockAt(blockIndex(m_lastLinkRef) + 1, child);
    } else {
        appendBlock(child);
    }

    m_lastLinkRef = child;
}

MainWindow *BlocksPane::mainWindow() const
{
    return m_mainWindow;
}

QUndoStack *BlocksPane::undoStack() const
{
    return m_undo;
}

void BlocksPane::load(const QString &fileName,
                      const QString &markdown,
                      const QString &wd)
{
    stop();

    setUpdatesEnabled(false);

    if (childrenLayout()) {
        childrenLayout()->setEnabled(false);
    }

    m_docName = wd + QDir::separator() + fileName;

    QString tmpString = markdown;
    QTextStream stream(&tmpString);

    setDocument(m_parser.parse(stream, wd, fileName));

    BlocksCollector c;
    c.collect(m_hash, settings(), document(), this, m_workingThread, m_editor, wd);

    childrenLayout()->addStretch();

    init();

    if (childrenLayout()) {
        childrenLayout()->setEnabled(true);
        childrenLayout()->activate();
    }

    updateGeometry();
    setUpdatesEnabled(true);

    m_undo->clear();
}

void BlocksPane::stop()
{
    setUpdatesEnabled(false);

    if (childrenLayout()) {
        childrenLayout()->setEnabled(false);
    }

    int i = 0;

    while (!childrenBlocks().isEmpty()) {
        delete takeBlockAt(0);

        if (++i == 10) {
            QApplication::processEvents();
            i = 0;
        }
    }

    while (QLayoutItem *item = childrenLayout()->takeAt(0)) {
        delete item;
    }

    if (childrenLayout()) {
        childrenLayout()->setEnabled(true);
        childrenLayout()->activate();
    }

    updateGeometry();
    setUpdatesEnabled(true);

    m_footnotesCount = 0;
    m_firstFootnote = nullptr;
    m_lastFootnote = nullptr;
    m_linkRefsCount = 0;
    m_lastLinkRef = nullptr;
    m_undo->clear();
}

inline void copyLink(MD::Link &l1,
                     MD::Link &l2,
                     QSharedPointer<MD::Document> doc)
{
    l1.setImg(l2.img());
    l1.applyLinkBase(l2, doc.get());
}

void BlocksPane::hideEditor()
{
    if (m_editor.m_current && m_editor.m_parent && m_editor.m_idx != -1) {
        setUpdatesEnabled(false);

        if (childrenLayout()) {
            childrenLayout()->setEnabled(false);
        }

        QString tmpString = m_editor.m_parent->prepareEdits(m_editor.m_editor->content());
        QTextStream stream(&tmpString);

        QFileInfo info(docName());

        auto restoreRefLink = [this, &info]() {
            m_editor.m_parent->insertBlockAt(m_editor.m_idx,
                                             new LinkRef(info.absolutePath(),
                                                         settings(),
                                                         static_cast<MD::Link *>(m_editor.m_current),
                                                         m_workingThread,
                                                         m_editor,
                                                         this,
                                                         m_doc,
                                                         this,
                                                         this));
        };

        switch (m_editor.m_current->type()) {
        case MD::ItemType::Link: {
            const auto doc = m_parser.parse(stream, info.absolutePath(), info.fileName());

            if (doc->items().size() == 1 && doc->labeledLinks().size() == 1) {
                auto it = doc->labeledLinks().cbegin();

                auto l = static_cast<MD::Link *>(m_editor.m_current);

                if (it.key() == l->text()) {
                    copyLink(*l, *it.value().get(), m_doc);
                    m_editor.m_parent->insertBlockAt(m_editor.m_idx,
                                                     new LinkRef(info.absolutePath(),
                                                                 settings(),
                                                                 l,
                                                                 m_workingThread,
                                                                 m_editor,
                                                                 this,
                                                                 m_doc,
                                                                 this,
                                                                 this));
                } else {
                    restoreRefLink();
                }
            } else {
                restoreRefLink();
            }
        } break;

        default: {
            auto doc = QSharedPointer<MD::Document>::create();
            doc->setLabeledLinks(m_doc->labeledLinks());
            doc->setFootnotesMap(m_doc->footnotesMap());

            m_editor.m_parent->applyEdits(m_hash,
                                          m_parser.parse(stream, info.absolutePath(), info.fileName(), doc),
                                          info.absolutePath());
        } break;
        }

        init();

        m_editor.m_parent->removeEditor();
        m_editor.m_find->hide();
        m_editor.m_editorPane->hide();
        m_editor.m_editorPane->setParent(this);
        m_editor.m_parent = nullptr;
        m_editor.m_current = nullptr;
        m_editor.m_cell = nullptr;

        m_editor.m_idx = -1;

        deinitEditMenu();

        if (childrenLayout()) {
            childrenLayout()->setEnabled(true);
            childrenLayout()->activate();
        }

        updateGeometry();
        setUpdatesEnabled(true);

        m_mainWindow->pimpl()->m_mdStandardAction->setEnabled(false);
        m_mainWindow->pimpl()->initMarkdownMenu(true);
    }
}

void BlocksPane::initEditMenu()
{
    if (!m_editor.m_editorPane->isVisible()) {
        return;
    }

    m_mainWindow->pimpl()->m_mdStandardAction->setEnabled(true);

    if (m_standardEditMenu) {
        m_standardEditMenu->deleteLater();
        m_standardEditMenu = nullptr;
    }

    m_standardEditMenu = m_editor.m_editor->createStandardContextMenu(m_editor.m_editor->cursorRect().center());

    m_standardEditMenu->addSeparator();

    m_standardEditMenu->addAction(m_mainWindow->pimpl()->m_toggleFindAction);
    m_standardEditMenu->addSeparator();
    m_standardEditMenu->addAction(m_mainWindow->pimpl()->m_nextMisspelled);
    m_standardEditMenu->addSeparator();
    m_standardEditMenu->addAction(m_mainWindow->pimpl()->m_addTOCAction);

    m_mainWindow->pimpl()->m_editBlocksMenuAction->setMenu(m_standardEditMenu);

    connect(m_standardEditMenu, &QMenu::triggered, this, &BlocksPane::onEditMenuActionTriggered);

    const auto c = m_editor.m_editor->textCursor();

    m_mainWindow->pimpl()->m_formatMenu->menuAction()->setVisible(true);
    m_mainWindow->pimpl()->m_formatMenu->menuAction()->setEnabled(true);
    m_mainWindow->pimpl()->m_tabAction->setEnabled(c.hasSelection());
    m_mainWindow->pimpl()->m_backtabAction->setEnabled(c.hasSelection());

    m_undoAction->setEnabled(false);
    m_redoAction->setEnabled(false);
}

void BlocksPane::deinitEditMenu()
{
    if (m_standardEditMenu) {
        m_standardEditMenu->deleteLater();
        m_standardEditMenu = nullptr;
    }

    m_standardEditMenu = new QMenu(this);

    m_standardEditMenu->addAction(m_undoAction);
    m_undoAction->setEnabled(m_undo->canUndo());
    m_standardEditMenu->addAction(m_redoAction);
    m_redoAction->setEnabled(m_undo->canRedo());
    m_standardEditMenu->addSeparator();

    m_standardEditMenu->addAction(m_mainWindow->pimpl()->m_toggleFindAction);
    m_standardEditMenu->addSeparator();
    m_standardEditMenu->addAction(m_mainWindow->pimpl()->m_nextMisspelled);

    m_mainWindow->pimpl()->m_editBlocksMenuAction->setMenu(m_standardEditMenu);

    m_mainWindow->pimpl()->m_formatMenu->menuAction()->setVisible(false);
    m_mainWindow->pimpl()->m_formatMenu->menuAction()->setEnabled(false);
}

void BlocksPane::scrollTo(const QString &label)
{
    const auto it = m_doc->labeledHeadings().find(label);

    if (it != m_doc->labeledHeadings().cend()) {
        if (m_hash.contains(it.value().get())) {
            const auto w = m_hash[it.value().get()];
            const auto pos = w->mapTo(m_scroll->widget(), w->rect().topLeft());

            if (QScrollBar *vBar = m_scroll->verticalScrollBar()) {
                const auto v = pos.y() - m_scroll->viewport()->height() / 2;
                vBar->setValue(v);
            }
        }
    }
}

void BlocksPane::openUrl(const QString &url)
{
    if (url.startsWith(MD::s_numberSignChar)) {
        scrollTo(url);
    } else {
        QDesktopServices::openUrl(QUrl(url));
    }
}

void BlocksPane::onEditMenuActionTriggered(QAction *action)
{
    if (action != m_mainWindow->pimpl()->m_toggleFindAction) {
        m_editor.m_editor->setFocus();
    }
}

void BlocksPane::showEditorFor(Block *block)
{
    if (!block || block == this) {
        return;
    }

    if (m_editor.m_idx != -1) {
        hideEditor();
    }

    const auto idx = block->parentBlock()->blockIndex(block);

    if (idx != -1) {
        if (!block->parentBlock()->insertEditorFor(block)) {
            block->parentBlock()->insertEditorAt(idx);
        }

        m_editor.m_current = block->mdItem();

        if (m_editor.m_current->type() != MD::ItemType::TableCell) {
            block->parentBlock()->takeBlockAt(idx);
        }

        m_editor.m_parent = block->parentBlock();

        if (m_editor.m_current->type() == MD::ItemType::TableCell) {
            m_editor.m_cell = static_cast<TableCell *>(block);
        }

        m_editor.m_idx = idx;

        QString md;
        QTextStream stream(&md);
        stream << *block->mdItem();

        auto contextDoc = QSharedPointer<MD::Document>::create();
        contextDoc->setLabeledLinks(m_doc->labeledLinks());
        contextDoc->setFootnotesMap(m_doc->footnotesMap());

        m_editor.m_editor->setDocName(docName());
        m_editor.m_editor->setContextDocument(contextDoc);
        m_editor.m_editor->setText(md);

        initEditMenu();

        QTextDocument *doc = m_editor.m_editor->document();
        doc->setTextWidth(block->availableWidth());
        qreal totalHeight = 0;

        for (QTextBlock block = doc->begin(); block.isValid(); block = block.next()) {
            totalHeight += doc->documentLayout()->blockBoundingRect(block).height();
        }

        totalHeight += doc->documentMargin() * 2;

        m_editor.m_editor->setMinimumHeight(
            std::max(qRound(fontMetrics().lineSpacing() * 10 + doc->documentMargin() * 2), qRound(totalHeight)));
        block->parentBlock()->updateGeometry();

        block->setParent(nullptr);
        block->hide();

        if (m_editor.m_current->type() != MD::ItemType::TableCell) {
            block->deleteLater();
        }
    }
}

} /* namespace MdEditor */
