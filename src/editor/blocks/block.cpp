/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "block.h"
#include "../settings.h"
#include "const.h"
#include "utils.h"

// Qt include.
#include <QApplication>
#include <QEnterEvent>
#include <QPainter>
#include <QPalette>
#include <QStyleHints>

namespace MdEditor
{

//
// Handle
//

static const int s_handleWidth = 12;
static const int s_handleHeight = 5;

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
             QWidget *parent)
    : QWidget(parent)
    , m_settings(s)
    , m_useHandle(useHandle)
{
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
}

Block::~Block() = default;

void Block::init()
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->init();
    }

    updateFont(settings().m_blockFont);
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

void Block::appendBlock(Block *child)
{
    child->setParent(this);
    m_children.append(child);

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

    m_layout->insertWidget(idx, child);

    updateGeometry();
}

Block *Block::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    disconnect(ret, &Block::firstBaselineChanged, this, 0);
    m_layout->removeWidget(ret);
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
        m_hovered = true;

        update();
    }

    e->accept();
}

void Block::leaveEvent(QEvent *e)
{
    if (m_useHandle) {
        m_hovered = false;

        update();
    }

    e->accept();
}

void Block::paintEvent(QPaintEvent *)
{

}

void Block::updateFont(const QFont &f)
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->updateFont(f);
    }

    m_layout->setSpacing(spacingBetweenBlocks(f));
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
}

} /* namespace MdEditor */
