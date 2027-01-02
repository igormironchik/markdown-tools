/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "link.h"
#include "../settings.h"

// Qt include.
#include <QPainter>
#include <QPalette>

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

MD::Item *InlineBlock::link() const
{
    return m_l;
}

bool InlineBlock::isPartOfLink(MD::Item *l) const
{
    return (isLink() && m_l == l);
}

QColor InlineBlock::color(bool forceLink) const
{
    if (isLink() || forceLink) {
        if (settings().m_colors.m_enabled) {
            return settings().m_colors.m_linkColor;
        }
    }

    return parentWidget()->palette().color(QPalette::Text);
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

void InlineBlock::draw(QPainter &,
                       bool)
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

void InlineBlock::drawUnderline(QPainter &p,
                                bool draw) const
{
    if (draw) {
        p.save();
        p.setPen(color(true));
        p.drawLine(rect().x(),
                   rect().y() + baseline() + 1,
                   rect().x() + rect().width() + 1,
                   rect().y() + baseline() + 1);
        p.restore();
    }
}

} /* namespace MdEditor */
