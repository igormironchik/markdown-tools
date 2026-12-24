/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "link.h"
#include "../settings.h"

namespace MdEditor
{

//
// InlineBlock
//

InlineBlock::InlineBlock(const Settings &s,
                         MD::Link *l,
                         QThread *thread,
                         QWidget *parent)
    : m_l(l)
    , m_settings(s)
    , m_workingThread(thread)
    , m_parent(parent)
{
}

InlineBlock::~InlineBlock() = default;

bool InlineBlock::isLink() const
{
    return m_l != nullptr;
}

int InlineBlock::baseline() const
{
    return 0;
}

const Settings &InlineBlock::settings() const
{
    return m_settings;
}

void InlineBlock::init()
{
    updateFont(settings().m_blockFont);
}

void InlineBlock::updateFont(const QFont &f)
{
    m_font = f;
}

QSize InlineBlock::size() const
{
    return QSize(0, 0);
}

void InlineBlock::draw(QPainter &)
{
}

const QFont &InlineBlock::font() const
{
    return m_font;
}

const QRect &InlineBlock::rect() const
{
    return m_rect;
}

void InlineBlock::setRect(const QRect &r)
{
    m_rect = r;
}

QWidget *InlineBlock::parentWidget() const
{
    return m_parent;
}

void InlineBlock::updateWorkingDir(const QString &)
{
}

int InlineBlock::heightForWidth(int) const
{
    return size().width();
}

QThread *InlineBlock::workingThread() const
{
    return m_workingThread;
}

void InlineBlock::tryResize(int)
{
}

} /* namespace MdEditor */
