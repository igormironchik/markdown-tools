/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "text.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QPainter>
#include <QFontMetrics>

namespace MdEditor
{

//
// Text
//

Text::Text(MD::Text *t,
           QWidget *parent)
    : BlockBase(parent)
    , m_t(t)
{
}

Text::~Text() = default;

QSize Text::sizeHint() const
{
    return minimumSizeHint();
}

QSize Text::minimumSizeHint() const
{
    QFontMetrics fm = fontMetrics();

    return QSize(fm.horizontalAdvance(m_t->text()), fm.lineSpacing());
}

void Text::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawText(rect(), Qt::AlignCenter, m_t->text());
}

} /* namespace MdEditor */
