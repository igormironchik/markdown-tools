/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "block.h"
#include "../settings.h"
#include "blockscollector.h"
#include "blockspane.h"
#include "const.h"
#include "itemreplacer.h"
#include "utils.h"

// Qt include.
#include <QApplication>
#include <QEnterEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QStyleHints>

namespace MdEditor
{

//
// Handle
//

void drawHandle(QPainter &p,
                QWidget *w,
                const QRect &r)
{
    static const QString s_text = QString(2, QChar(0x205D));

    p.setFont(QApplication::font());
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    const auto isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    p.setBrush(w->palette().color(isDark ? QPalette::Light : QPalette::Dark));
    p.drawRoundedRect(r, s_margin, s_margin);
    p.setPen(w->palette().color(QPalette::WindowText));
    p.drawText(r, Qt::AlignCenter, s_text);
}

//
// BlocksCollection
//

Block::Block(const Settings &s,
             bool useHandle,
             QThread *thread,
             const EditorStuff &editor,
             Block *parentBlock,
             QSharedPointer<MD::Document> doc,
             QWidget *parentWidget,
             BlocksPane *pane)
    : QWidget(parentWidget)
    , m_settings(s)
    , m_parent(parentBlock)
    , m_thread(thread)
    , m_pane(pane)
    , m_editor(editor)
    , m_doc(doc)
    , m_useHandle(useHandle)
{
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);

    QSizePolicy sp(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);
}

Block::~Block() = default;

bool Block::insertEditorFor(QWidget *)
{
    return false;
}

void Block::insertEditorAt(int idx)
{
    if (childrenLayout()) {
        childrenLayout()->insertWidget(idx, m_editor.m_editorPane);
        m_editor.m_editor->show();
        m_editor.m_editorPane->show();
        m_editor.m_editor->setFocus();
        m_editor.m_editorPane->updateGeometry();
        updateGeometry();
    }
}

void Block::removeEditor()
{
    if (childrenLayout()) {
        childrenLayout()->removeWidget(m_editor.m_editorPane);
    }
}

QString Block::prepareEdits(QString md)
{
    return md;
}

void processHeading(QSharedPointer<MD::Document> doc,
                    QSharedPointer<MD::Item> item)
{
    if (item->type() == MD::ItemType::Heading) {
        auto headings = doc->labeledHeadings();

        const auto h = item.staticCast<MD::Heading>();

        for (const auto &l : std::as_const(h->labelVariants())) {
            headings.insert(l, h);
        }

        doc->setLabeledHeadings(headings);
    }
}

void Block::applyEdits(QHash<MD::Item *,
                             Block *> &hash,
                       QSharedPointer<MD::Document> collectFrom,
                       const QString &wd)
{
    if (collectFrom->items().size() > 1) {
        auto p = replace(document(), editor().m_current, collectFrom->items().at(1));

        if (p.first && p.second > -1) {
            for (auto i = 2; i < collectFrom->items().size(); ++i) {
                processHeading(document(), collectFrom->items().at(i));
                p.first->insertItem(++p.second, collectFrom->items().at(i));
            }

            BlocksCollector c;
            c.collect(hash,
                      settings(),
                      document(),
                      m_pane,
                      editor().m_parent,
                      workingThread(),
                      m_editor,
                      collectFrom,
                      editor().m_idx,
                      wd);
        }
    }
}

Block *Block::parentBlock() const
{
    return m_parent;
}

QSharedPointer<MD::Document> Block::document() const
{
    return m_doc;
}

void Block::setDocument(QSharedPointer<MD::Document> doc)
{
    m_doc = doc;
}

const EditorStuff &Block::editor() const
{
    return m_editor;
}

QThread *Block::workingThread() const
{
    return m_thread;
}

MD::Item *Block::mdItem() const
{
    return nullptr;
}

int Block::availableWidth() const
{
    return width() - contentsRect().left();
}

BlocksPane *Block::blocksPane() const
{
    return m_pane;
}

bool Block::isEditingEnabled() const
{
    return true;
}

bool Block::hasHeightForWidth() const
{
    return sizePolicy().hasHeightForWidth();
}

int Block::heightForWidth(int w) const
{
    if (m_layout) {
        const int h = m_layout->heightForWidth(w - contentsMargins().left());

        if (h > 0) {
            return h;
        }
    }

    return sizeHint().height();
}

void Block::init()
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->init();
    }

    updateFont(settings().m_blockFont);

    update();
}

int Block::firstBaseline() const
{
    return (!childrenBlocks().isEmpty() ? childrenBlocks().front()->firstBaseline() : -1);
}

void Block::updateWorkingDir(const QString &wd)
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->updateWorkingDir(wd);
    }
}

bool Block::hovered() const
{
    return m_hovered;
}

void Block::appendBlock(Block *child)
{
    child->setParent(this);
    m_children.append(child);

    if (m_layout) {
        m_layout->addWidget(child);
    }

    if (m_children.size() == 1) {
        connect(child, &Block::firstBaselineChanged, this, &Block::firstBaselineChanged);
    }

    updateGeometry();
}

void Block::insertBlockAt(qsizetype idx,
                          Block *child)
{
    child->setParent(this);
    m_children.insert(idx, child);

    if (m_children.size() == 1) {
        connect(child, &Block::firstBaselineChanged, this, &Block::firstBaselineChanged);
    }

    if (m_layout) {
        m_layout->insertWidget(idx, child);
    }

    updateGeometry();
}

Block *Block::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    disconnect(ret, &Block::firstBaselineChanged, this, 0);

    if (m_layout) {
        m_layout->removeWidget(ret);
    }

    ret->setParent(nullptr);

    if (idx == 0 && !m_children.isEmpty()) {
        connect(m_children.at(0), &Block::firstBaselineChanged, this, &Block::firstBaselineChanged);
    }

    updateGeometry();

    return ret;
}

qsizetype Block::blockIndex(Block *child)
{
    return m_children.indexOf(child);
}

QVector<Block *> &Block::childrenBlocks()
{
    return m_children;
}

const QVector<Block *> &Block::childrenBlocks() const
{
    return m_children;
}

void Block::enterEvent(QEnterEvent *e)
{
    if (m_useHandle) {
        setContentsMargins(contentsMargins().left() + s_handleWidth + s_margin, 0, 0, 0);
        m_hovered = true;
        Q_EMIT updateLayout();

        update();
    }

    e->accept();
}

void Block::leaveEvent(QEvent *e)
{
    if (m_useHandle) {
        setContentsMargins(contentsMargins().left() - s_handleWidth - s_margin, 0, 0, 0);
        m_hovered = false;
        Q_EMIT updateLayout();

        update();
    }

    e->accept();
}

void Block::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    if (m_hovered) {
        drawHandle(p, this, QRect(0, 0, s_handleWidth, height()));
    }
}

void Block::mousePressEvent(QMouseEvent *e)
{
    if (mdItem() && isEditingEnabled()) {
        if (e->button() == Qt::LeftButton) {
            m_pressed = true;
        }

        e->accept();
    } else {
        e->ignore();
    }
}

void Block::mouseReleaseEvent(QMouseEvent *e)
{
    if (mdItem() && isEditingEnabled()) {
        if (e->button() == Qt::LeftButton && m_pressed) {
            m_pressed = false;

            m_pane->showEditorFor(this);

            e->accept();
        }
    }

    e->ignore();
}

void Block::updateFont(const QFont &f)
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->updateFont(f);
    }

    if (m_layout) {
        m_layout->setSpacing(spacingBetweenBlocks(f));
    }
}

const Settings &Block::settings() const
{
    return m_settings;
}

QVBoxLayout *Block::childrenLayout() const
{
    return m_layout;
}

void Block::initLayout()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(spacingBetweenBlocks(font()));
    m_layout->setSizeConstraint(QLayout::SetMinimumSize);
}

} /* namespace MdEditor */
