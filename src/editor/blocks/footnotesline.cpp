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
{
}

FootnotesLine::~FootnotesLine() = default;

QSize FootnotesLine::sizeHint() const
{
    return minimumSizeHint();
}

QSize FootnotesLine::minimumSizeHint() const
{
    const auto fm = fontMetrics();
    return QSize(fm.averageCharWidth(), fm.lineSpacing());
}

void FootnotesLine::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);

    QStyleOptionFrame opt;
    opt.initFrom(this);
    opt.rect = QRect(contentsRect().x(), contentsRect().y() + contentsRect().height() / 2, contentsRect().width(), 1);
    opt.frameShape = QFrame::HLine;
    opt.lineWidth = 1;
    opt.midLineWidth = 0;
    opt.state = QStyle::State_Sunken;

    style()->drawPrimitive(QStyle::PE_Frame, &opt, &p, this);
}

} /* namespace MdEditor */
