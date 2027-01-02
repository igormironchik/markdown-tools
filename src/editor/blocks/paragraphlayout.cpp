/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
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

int ParagraphLayout::setGeometry(const QRect &rect)
{
    m_rect = rect;
    return doLayout(rect, false);
}

int ParagraphLayout::firstBaseline() const
{
    return m_firstBaseline;
}

void ParagraphLayout::draw(QPainter &p)
{
    for (const auto &item : std::as_const(m_items)) {
        item->draw(p, item->isPartOfLink(m_linkCursorUnder));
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

void ParagraphLayout::clear()
{
    m_items.clear();

    invalidate();
}

void ParagraphLayout::setLinkCursorUnder(MD::Item *link)
{
    m_linkCursorUnder = link;
}

InlineBlock *ParagraphLayout::itemUnder(const QPoint &p) const
{
    for (const auto &item : std::as_const(m_items)) {
        if (item->rect().contains(p)) {
            return item.get();
        }
    }

    return nullptr;
}

QSize ParagraphLayout::optimalSize(qreal aspectRatio) const
{
    if (m_items.isEmpty()) {
        return QSize(0, 0);
    }

    qreal totalArea = 0;
    int maxBlockWidth = 0;

    for (const auto &block : m_items) {
        const QSize s = block->size();
        if (s.isEmpty()) {
            continue;
        }

        maxBlockWidth = std::max(maxBlockWidth, s.width());
        totalArea += (qreal)s.width() * (qreal)s.height();
    }

    if (totalArea == 0) {
        return QSize(0, 0);
    }

    int targetWidth = qRound(qSqrt(totalArea * aspectRatio));
    targetWidth = std::max(targetWidth, maxBlockWidth);

    int currentRowWidth = 0;
    int currentRowHeight = 0;

    int actualMaxWidth = 0;
    int totalHeight = 0;

    for (const auto &block : m_items) {
        const QSize s = block->size();
        if (s.isEmpty()) {
            continue;
        }

        int neededWidth = (currentRowWidth == 0) ? s.width() : (currentRowWidth + s.width());

        if (currentRowWidth > 0 && neededWidth > targetWidth) {
            actualMaxWidth = std::max(actualMaxWidth, currentRowWidth);
            totalHeight += currentRowHeight;
            currentRowWidth = s.width();
            currentRowHeight = s.height();
        } else {
            currentRowWidth = neededWidth;
            currentRowHeight = std::max(currentRowHeight, s.height());
        }
    }

    if (currentRowWidth > 0) {
        actualMaxWidth = std::max(actualMaxWidth, currentRowWidth);
        totalHeight += currentRowHeight;
    }

    return QSize(actualMaxWidth, totalHeight);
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
        item->tryResize(rect.width());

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
