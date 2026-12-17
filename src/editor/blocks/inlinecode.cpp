/*
    SPDX-FileCopyrightInlineCode: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "inlinecode.h"
#include "../settings.h"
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
                       QWidget *parent,
                       MD::Link *inLink)
    : InlineBlock(s,
                  inLink,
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
    m_height = fm.lineSpacing() + s_margin;

    updateGeometry();
}

void InlineCode::updateFont(const QFont &)
{
    setFont(applyStyles(settings().m_font, m_c->opts()));

    calcGeometry();
}

int InlineCode::baseline() const
{
    return fontMetrics().ascent();
}

QColor blendColors(const QColor &c1,
                   const QColor &c2,
                   qreal ratio = 0.5)
{
    ratio = qBound(0.0, ratio, 1.0);
    qreal invRatio = 1.0 - ratio;

    int r = qRound(c1.red() * invRatio + c2.red() * ratio);
    int g = qRound(c1.green() * invRatio + c2.green() * ratio);
    int b = qRound(c1.blue() * invRatio + c2.blue() * ratio);
    int a = qRound(c1.alpha() * invRatio + c2.alpha() * ratio);

    return QColor(r, g, b, a);
}

void InlineCode::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setPen(Qt::NoPen);
    const auto isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);

    if (isLink() && settings().m_colors.m_enabled) {
        p.setBrush(
            blendColors(palette().color(isDark ? QPalette::Midlight : QPalette::Mid), settings().m_colors.m_linkColor));
    } else {
        p.setBrush(palette().color(isDark ? QPalette::Midlight : QPalette::Mid));
    }

    p.drawRoundedRect(rect().adjusted(0, 0, 0, -s_margin), s_margin, s_margin);

    if (isLink() && settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_linkColor);
    } else {
        p.setPen(palette().color(QPalette::Text));
    }

    p.drawText(rect(), Qt::AlignHCenter | Qt::AlignTop, m_c->text());
}

} /* namespace MdEditor */
