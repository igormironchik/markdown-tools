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

ParagraphLayout::ParagraphLayout(QWidget *parent,
                                 int margin)
    : QLayout(parent)
{
    setContentsMargins(margin, margin, margin, margin);
}

ParagraphLayout::~ParagraphLayout()
{
    QLayoutItem *item;
    while ((item = takeAt(0))) {
        delete item;
    }
}

void ParagraphLayout::addItem(QLayoutItem *item)
{
    m_items.append(item);
}

int ParagraphLayout::count() const
{
    return m_items.size();
}

QLayoutItem *ParagraphLayout::itemAt(int index) const
{
    if (index >= 0 && index < m_items.size()) {
        return m_items.at(index);
    }

    return nullptr;
}

QLayoutItem *ParagraphLayout::takeAt(int index)
{
    if (index >= 0 && index < m_items.size()) {
        return m_items.takeAt(index);
    }

    return nullptr;
}

Qt::Orientations ParagraphLayout::expandingDirections() const
{
    return {};
}

bool ParagraphLayout::hasHeightForWidth() const
{
    return true;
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
    //const bool widthChanged = (geometry().width() != rect.width());
    QLayout::setGeometry(rect);
    doLayout(rect, false);

    // if (widthChanged) {
    //     if (QWidget *pw = parentWidget()) {
    //         pw->updateGeometry();
    //     }
    // }
}

void ParagraphLayout::invalidate()
{
    m_cachedWidth = -1;
    m_cachedHeight = -1;

    QLayout::invalidate();
}

int ParagraphLayout::firstBaseline() const
{
    return m_firstBaseline;
}

QSize ParagraphLayout::sizeHint() const
{
    static const int s_maxIdealWidth = 350;
    int width = 0;

    for (const QLayoutItem *item : std::as_const(m_items)) {
        width += item->sizeHint().width();
        if (width >= s_maxIdealWidth) {
            width = s_maxIdealWidth;
            break;
        }
    }

    const QMargins margins = contentsMargins();
    width += margins.left() + margins.right();

    const int height = heightForWidth(width);

    return QSize(width, height);
}

QSize ParagraphLayout::minimumSize() const
{
    QSize size;

    for (const QLayoutItem *item : std::as_const(m_items)) {
        size = size.expandedTo(item->minimumSize());
    }

    const QMargins margins = contentsMargins();
    size += QSize(margins.left() + margins.right(), margins.top() + margins.bottom());

    return size;
}

int ParagraphLayout::doLayout(const QRect &rect,
                              bool test) const
{
    int left, top, right, bottom;
    getContentsMargins(&left, &top, &right, &bottom);
    QRect effectiveRect = rect.adjusted(+left, +top, -right, -bottom);
    const int maxRight = effectiveRect.x() + effectiveRect.width();
    int x = effectiveRect.x();
    int y = effectiveRect.y();
    int lineHeight = 0;

    struct Item {
        QLayoutItem *m_item;
        int m_baseline;
    };

    QVector<Item> row;
    int baseline = 0;
    bool first = true;
    int newFirstBaseline = m_firstBaseline;

    auto layoutRow = [&]() {
        if (!test) {
            for (const auto &item : std::as_const(row)) {
                auto g = item.m_item->geometry();
                g.moveTop(g.y() + baseline - item.m_baseline);
                item.m_item->setGeometry(g);
            }

            if (first && !test) {
                newFirstBaseline = baseline;
                first = false;
            }
        }

        row.clear();
    };

    for (QLayoutItem *item : std::as_const(m_items)) {
        auto m = dynamic_cast<Math *>(item->widget());
        if (item->widget() && (dynamic_cast<Image *>(item->widget()) || (m && !m->isInline()))) {
            if (x != effectiveRect.x()) {
                layoutRow();
                baseline = 0;
                x = effectiveRect.x();
                y += lineHeight;
            }

            lineHeight =
                item->hasHeightForWidth() ? item->heightForWidth(effectiveRect.width()) : item->sizeHint().height();

            if (!test) {
                item->setGeometry(QRect(x, y, effectiveRect.width(), lineHeight));
            }

            y += lineHeight;

            lineHeight = 0;

            continue;
        }

        const QSize itemSize = item->sizeHint();

        int nextX = x + itemSize.width();
        if (nextX > maxRight && lineHeight > 0) {
            x = effectiveRect.x();
            y += lineHeight;
            nextX = x + itemSize.width();
            lineHeight = 0;

            layoutRow();

            baseline = 0;
        }

        if (!test) {
            const auto itemBaseline = static_cast<InlineBlock *>(item->widget())->baseline();
            baseline = std::max(baseline, itemBaseline);
            item->setGeometry(QRect(QPoint(x, y), itemSize));
            row.append({item, itemBaseline});
        }

        x = nextX;
        lineHeight = qMax(lineHeight, itemSize.height());
    }

    layoutRow();

    if (!test && m_firstBaseline != newFirstBaseline) {
        auto *that = const_cast<ParagraphLayout *>(this);
        that->m_firstBaseline = newFirstBaseline;
        Q_EMIT that->firstBaselineChanged();
    }

    return y + lineHeight + bottom;
}

} /* namespace MdEditor */
