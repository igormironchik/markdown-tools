/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "paragraphlayout.h"
#include "image.h"
#include "link.h"
#include "math.h"

// Qt include.
#include <QWidget>

namespace MdEditor
{

//
// ParagraphLayout
//

ParagraphLayout::ParagraphLayout() = default;

ParagraphLayout::~ParagraphLayout() = default;

void ParagraphLayout::addBlock(QSharedPointer<InlineBlock> b)
{
    m_items.append(b);
}

int ParagraphLayout::count() const
{
    return m_items.size();
}

InlineBlock *ParagraphLayout::blockAt(int index) const
{
    if (index >= 0 && index < m_items.size()) {
        return m_items.at(index).get();
    }

    return nullptr;
}

int ParagraphLayout::heightForWidth(int width) const
{
    if (m_cachedWidth != width) {
        ParagraphLayout *that = const_cast<ParagraphLayout *>(this);
        that->m_cachedHeight = doLayout(QRect(0, 0, width, 0), true);
        that->m_cachedWidth = width;
    }

    return m_cachedHeight;
}

void ParagraphLayout::setGeometry(const QRect &rect)
{
    m_rect = rect;
    doLayout(rect, false);
}

int ParagraphLayout::firstBaseline() const
{
    return m_firstBaseline;
}

void ParagraphLayout::draw(QPainter &p)
{
    for (const auto &item : std::as_const(m_items)) {
        item->draw(p);
    }
}

void ParagraphLayout::invalidate()
{
    m_cachedWidth = -1;
}

void ParagraphLayout::setFirstBaselineListener(std::function<void(void)> f)
{
    m_baselineListener = f;
}

int ParagraphLayout::oneLineWidth() const
{
    int w = 0;

    for (const auto &item : std::as_const(m_items)) {
        w += item->size().width();
    }

    return w;
}

int ParagraphLayout::doLayout(const QRect &rect,
                              bool test) const
{
    const int maxRight = rect.x() + rect.width();
    int x = rect.x();
    int y = rect.y();
    int lineHeight = 0;

    struct Item {
        QSharedPointer<InlineBlock> m_item;
        int m_baseline;
    };

    QVector<Item> row;
    int baseline = 0;
    bool first = true;
    int newFirstBaseline = m_firstBaseline;

    auto layoutRow = [&]() {
        if (!test) {
            for (const auto &item : std::as_const(row)) {
                auto g = item.m_item->rect();
                g.moveTop(g.y() + baseline - item.m_baseline);
                item.m_item->setRect(g);
            }

            if (first && !test) {
                newFirstBaseline = baseline;
                first = false;
            }
        }

        row.clear();
    };

    for (const auto &item : std::as_const(m_items)) {
        auto m = dynamic_cast<Math *>(item.get());
        if (dynamic_cast<Image *>(item.get()) || (m && !m->isInline())) {
            if (x != rect.x()) {
                layoutRow();
                baseline = 0;
                x = rect.x();
                y += lineHeight;
            }

            lineHeight = item->size().height();

            if (!test) {
                item->setRect(QRect(x, y, rect.width(), lineHeight));
            }

            y += lineHeight;

            lineHeight = 0;

            continue;
        }

        const QSize itemSize = item->size();

        int nextX = x + itemSize.width();
        if (nextX > maxRight && lineHeight > 0) {
            x = rect.x();
            y += lineHeight;
            nextX = x + itemSize.width();
            lineHeight = 0;

            layoutRow();

            baseline = 0;
        }

        if (!test) {
            const auto itemBaseline = item->baseline();
            baseline = std::max(baseline, itemBaseline);
            item->setRect(QRect(QPoint(x, y), itemSize));
            row.append({item, itemBaseline});
        }

        x = nextX;
        lineHeight = qMax(lineHeight, itemSize.height());
    }

    layoutRow();

    if (!test && m_firstBaseline != newFirstBaseline) {
        auto *that = const_cast<ParagraphLayout *>(this);
        that->m_firstBaseline = newFirstBaseline;

        if (m_baselineListener) {
            m_baselineListener();
        }
    }

    return y + lineHeight;
}

} /* namespace MdEditor */
