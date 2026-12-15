/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnotesline.h"

// Qt include.
#include <QPainter>
#include <QStyleOptionFrame>

namespace MdEditor
{

//
// FootnotesLine
//

FootnotesLine::FootnotesLine(const Settings &s,
                             QWidget *parent)
    : BlockBase(s,
                parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

FootnotesLine::~FootnotesLine() = default;

QSize FootnotesLine::sizeHint() const
{
    return minimumSizeHint();
}

QSize FootnotesLine::minimumSizeHint() const
{
    return QSize(10, 1);
}

void FootnotesLine::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    QStyleOptionFrame opt;
    opt.initFrom(this);
    opt.rect = rect();
    opt.frameShape = QFrame::HLine;
    opt.lineWidth = 1;
    opt.midLineWidth = 0;
    opt.state = QStyle::State_Sunken;

    style()->drawPrimitive(QStyle::PE_Frame, &opt, &p, this);
}

} /* namespace MdEditor */
