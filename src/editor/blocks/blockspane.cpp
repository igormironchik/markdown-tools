/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "../editor.h"
#include "../find.h"
#include "blockscollector.h"
#include "const.h"
#include "itemreplacer.h"
#include "utils.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// Qt include.
#include <QApplication>
#include <QDir>
#include <QScopedValueRollback>
#include <QSpacerItem>
#include <QStackedWidget>
#include <QThread>
#include <QVBoxLayout>
#include <QTextDocument>
#include <QTextBlock>

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(const Settings &s,
                       MainWindow *mainWindow,
                       QStringListModel *tocModel,
                       QWidget *parent)
    : Block(s,
            false,
            nullptr,
            m_editor,
            nullptr,
            nullptr,
            parent,
            this)
    , m_workingThread(new QThread(this))
{
    setContentsMargins(s_margin, s_margin, s_margin, s_margin);

    m_workingThread->start();

    m_editor.m_editorPane = new QWidget(this);
    m_editor.m_editor = new Editor(m_editor.m_editorPane, mainWindow, tocModel);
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

    auto sp = QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);

    initLayout();
}

BlocksPane::~BlocksPane()
{
    m_workingThread->quit();
    m_workingThread->wait();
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

    m_editor.m_editor->applySettings(settings());

    update();
}

void BlocksPane::updateFont(const QFont &f)
{
    Block::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
}

Find *BlocksPane::find() const
{
    return m_editor.m_find;
}

Editor *BlocksPane::editor() const
{
    return m_editor.m_editor;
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
    c.collect(m_hash, settings(), document(), this, m_workingThread, m_editor);

    childrenLayout()->addStretch();

    init();

    if (childrenLayout()) {
        childrenLayout()->setEnabled(true);
        childrenLayout()->activate();
    }

    updateGeometry();
    setUpdatesEnabled(true);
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
}

void BlocksPane::hideEditor()
{
    if (m_editor.m_current && m_editor.m_parent && m_editor.m_idx != -1) {
        setUpdatesEnabled(false);

        if (childrenLayout()) {
            childrenLayout()->setEnabled(false);
        }

        QString tmpString = m_editor.m_editor->content();
        QTextStream stream(&tmpString);

        QFileInfo info(docName());

        auto doc = m_parser.parse(stream, info.absolutePath(), info.fileName());

        if (doc->items().size() > 1) {
            auto p = replace(document(), m_editor.m_current, doc->items().at(1));

            if (p.first && p.second > -1) {
                for (auto i = 2; i < doc->items().size(); ++i) {
                    p.first->insertItem(++p.second, doc->items().at(i));
                }

                BlocksCollector c;
                c.collect(m_hash,
                          settings(),
                          document(),
                          this,
                          m_editor.m_parent,
                          m_workingThread,
                          m_editor,
                          doc,
                          m_editor.m_idx);

                init();
            }
        }

        m_editor.m_parent->childrenLayout()->removeWidget(m_editor.m_editorPane);
        m_editor.m_find->hide();
        m_editor.m_editorPane->hide();
        m_editor.m_editorPane->setParent(this);
        m_editor.m_parent = nullptr;
        m_editor.m_current = nullptr;
        m_editor.m_idx = -1;

        if (childrenLayout()) {
            childrenLayout()->setEnabled(true);
            childrenLayout()->activate();
        }

        updateGeometry();
        setUpdatesEnabled(true);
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
        block->parentBlock()->insertEditorAt(idx);
        auto i = block->parentBlock()->takeBlockAt(idx);
        m_editor.m_current = i->mdItem();
        m_editor.m_parent = block->parentBlock();
        m_editor.m_idx = idx;

        QString md;
        QTextStream stream(&md);
        stream << *i->mdItem();

        m_editor.m_editor->setText(md);

        QTextDocument *doc = m_editor.m_editor->document();
        doc->setTextWidth(block->parentBlock()->availableWidth());
        qreal totalHeight = 0;

        for (QTextBlock block = doc->begin(); block.isValid(); block = block.next()) {
            totalHeight += doc->documentLayout()->blockBoundingRect(block).height();
        }

        totalHeight += doc->documentMargin() * 2;

        m_editor.m_editor->setMinimumHeight(qRound(totalHeight));
        block->parentBlock()->updateGeometry();

        block->setParent(nullptr);
        block->hide();
        block->deleteLater();
    }
}

} /* namespace MdEditor */
