/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

// Qt include.
#include <QList>
#include <QRect>
#include <QStyle>

// C++ include.
#include <functional>

namespace MD
{

class Item;

}

namespace MdEditor
{

//
// ParagraphLayout
//

class ParagraphLayout
{
    void firstBaselineChanged() const;

public:
    ParagraphLayout();
    ~ParagraphLayout();

    void addBlock(QSharedPointer<InlineBlock> b);
    int heightForWidth(int width) const;
    int count() const;
    InlineBlock *blockAt(int index) const;
    void setGeometry(const QRect &rect);
    int firstBaseline() const;
    void draw(QPainter &p);
    void invalidate();
    void setFirstBaselineListener(std::function<void(void)> f);
    QSize optimalSize(qreal aspectRatio = 1.0) const;
    void clear();
    void setLinkCursorUnder(MD::Item *link);
    InlineBlock *itemUnder(const QPoint &p) const;

private:
    int doLayout(const QRect &rect,
                 bool test) const;

    QRect m_rect;
    QVector<QSharedPointer<InlineBlock>> m_items;
    int m_cachedWidth = -1;
    int m_cachedHeight = -1;
    int m_firstBaseline = -1;
    std::function<void(void)> m_baselineListener;
    MD::Item *m_linkCursorUnder = nullptr;
}; // class ParagraphLayout

} /* namespace MdEditor */
