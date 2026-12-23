/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"
#include "const.h"
#include "utils.h"

// Qt include.
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

namespace MdEditor
{

//
// ListItem
//

ListItem::ListItem(const Settings &s,
                   MD::ListItem *li,
                   QThread *thread,
                   bool useHandle,
                   const EditorStuff &editor,
                   QWidget *parent)
    : Block(s,
            useHandle,
            thread,
            editor,
            parent)
    , m_li(li)
{
    connect(this, &ListItem::firstBaselineChanged, this, &ListItem::onFirstBaselineChanged);

    initLayout();
}

ListItem::~ListItem() = default;

void ListItem::updateFont(const QFont &f)
{
    Block::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
}

void ListItem::onFirstBaselineChanged()
{
    // if (m_text.isEmpty()) {
    //     m_markerHeight = b / 2 + s_radius * 2;
    // } else {
    //     m_markerHeight = b;
    // }
}

void ListItem::setMarkerWidth(int w)
{
    m_markerWidth = w;

    update();
}

void ListItem::setMarkerText(const QString &t)
{
    m_text = t;

    update();
}

void ListItem::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (m_text.isEmpty()) {
        p.setPen(Qt::NoPen);
        p.setBrush(palette().color(QPalette::Highlight));
        const auto r = rect();
        p.drawEllipse(QRect(r.left(), r.bottom() - s_radius * 2, s_radius * 2, s_radius * 2));
    } else {
        p.drawText(rect().x() + rect().width() - fontMetrics().horizontalAdvance(m_text), height(), m_text);
    }
}

} /* namespace MdEditor */
