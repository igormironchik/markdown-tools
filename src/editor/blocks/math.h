/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

// Qt include.
#include <QPixmap>

namespace MD
{

class Math;

}

namespace MdEditor
{

//
// Math
//

//! Math.
class Math : public InlineBlock
{
public:
    Math(const Settings &s,
         MD::Math *m,
         MD::Link *inLink,
         QThread *thread,
         QWidget *parent);
    ~Math() override;

    bool isInline() const;

    int baseline() const override;
    void updateFont(const QFont &f) override;
    void draw(QPainter &p,
              bool highlightLink) override;
    QSize size() const override;

private:
    void initPixmap();

private:
    QSize m_size;
    QPixmap m_expr;
    MD::Math *m_m = nullptr;
    int m_baseline = 0;
}; // class Math

} /* namespace MdEditor */
