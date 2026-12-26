/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"
#include "utils.h"
#include "itemreplacer.h"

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
                   Block *parentBlock,
                   QSharedPointer<MD::Document> doc,
                   QWidget *parentWidget,
                   BlocksPane *pane)
    : Block(s,
            useHandle,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_li(li)
{
    setContentsMargins(contentsMargins().left() + m_markerWidth, 0, 0, 0);

    connect(this, &ListItem::firstBaselineChanged, this, qOverload<>(&QWidget::update));

    initLayout();
}

ListItem::~ListItem() = default;

QSize ListItem::sizeHint() const
{
    return minimumSizeHint();
}

QSize ListItem::minimumSizeHint() const
{
    const auto s = Block::sizeHint();
    return QSize(s.width() + m_markerWidth, s.height());
}

bool ListItem::isEditingEnabled() const
{
    return false;
}

void ListItem::updateFont(const QFont &f)
{
    Block::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));

    updateGeometry();
    update();
}

MD::Item *ListItem::mdItem() const
{
    return m_li;
}

void ListItem::setMarkerWidth(int w)
{
    setContentsMargins(contentsMargins().left() - m_markerWidth + w + s_margin, 0, 0, 0);

    m_markerWidth = w + s_margin;

    update();
}

void ListItem::setMarkerText(const QString &t)
{
    m_text = t;

    update();
}

int ListItem::firstBaseline() const
{
    const auto inBlock = Block::firstBaseline();

    if (inBlock >= 0) {
        auto that = const_cast<ListItem *>(this);
        that->m_cachedBaseLine = inBlock;
    }

    return (inBlock >= 0 ? inBlock : m_cachedBaseLine);
}

void ListItem::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (m_text.isEmpty()) {
        p.setPen(Qt::NoPen);
        p.setBrush(palette().color(QPalette::Highlight));
        const auto x = rect().x() + contentsMargins().left() - m_markerWidth;
        p.drawEllipse(QRect(x, firstBaseline() - firstBaseline() / 2, s_radius * 2, s_radius * 2));
    } else {
        auto f = font();
        f.setBold(true);
        auto fm = QFontMetrics(f);
        const auto x = rect().x() + contentsMargins().left() - fm.horizontalAdvance(m_text) - s_margin;
        p.setFont(f);
        p.drawText(x, firstBaseline(), m_text);
    }
}

} /* namespace MdEditor */
