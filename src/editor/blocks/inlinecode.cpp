/*
    SPDX-FileCopyrightInlineCode: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "inlinecode.h"
#include "const.h"
#include "utils.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QApplication>
#include <QPainter>
#include <QPalette>
#include <QStyleHints>

namespace MdEditor
{

//
// InlineCode
//

InlineCode::InlineCode(const Settings &s,
                       MD::Code *c,
                       QWidget *parent)
    : BlockBase(s,
                parent)
    , m_c(c)
{
}

InlineCode::~InlineCode() = default;

QSize InlineCode::sizeHint() const
{
    return minimumSizeHint();
}

QSize InlineCode::minimumSizeHint() const
{
    return QSize(m_width, m_height);
}

void InlineCode::calcGeometry()
{
    QFontMetrics fm = fontMetrics();

    m_width = fm.horizontalAdvance(m_c->text());
    m_height = fm.lineSpacing();

    updateGeometry();
}

void InlineCode::updateFont(const QFont &font)
{
    setFont(applyStyles(font, m_c->opts()));

    calcGeometry();
}

void InlineCode::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setPen(Qt::NoPen);
    const auto isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    p.setBrush(palette().color(isDark ? QPalette::Midlight : QPalette::Mid));
    p.drawRoundedRect(rect(), s_margin, s_margin);
    p.setPen(palette().color(QPalette::Text));
    p.drawText(rect(), Qt::AlignCenter, m_c->text());
}

} /* namespace MdEditor */
