/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnotesline.h"
#include "utils.h"

// Qt include.
#include <QHBoxLayout>
#include <QPainter>
#include <QStyleOptionFrame>

namespace MdEditor
{

//
// FootnotesLine
//

FootnotesLine::FootnotesLine(const Settings &s,
                             QThread *thread,
                             bool useHandle,
                             const EditorStuff &editor,
                             QWidget *parent)
    : Block(s,
            useHandle,
            thread,
            editor,
            parent)
{
}

FootnotesLine::~FootnotesLine() = default;

void FootnotesLine::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    QStyleOptionFrame opt;
    opt.initFrom(this);
    opt.rect = QRect(rect().x(), rect().y() + rect().height() / 2, rect().width(), 1);
    opt.frameShape = QFrame::HLine;
    opt.lineWidth = 1;
    opt.midLineWidth = 0;
    opt.state = QStyle::State_Sunken;

    style()->drawPrimitive(QStyle::PE_Frame, &opt, &p, this);
}

} /* namespace MdEditor */
