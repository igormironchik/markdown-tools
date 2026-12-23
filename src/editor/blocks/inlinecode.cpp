/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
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
                       MD::Link *inLink,
                       QThread *thread,
                       QWidget *parent)
    : InlineBlock(s,
                  inLink,
                  thread,
                  parent)
    , m_c(c)
{
}

InlineCode::~InlineCode() = default;

QSize InlineCode::size() const
{
    return m_size;
}

void InlineCode::calcGeometry()
{
    QFontMetrics fm(font());

    auto width = fm.horizontalAdvance(m_c->text());
    auto height = fm.lineSpacing() + 2;

    m_size = QSize(width, height);
}

void InlineCode::updateFont(const QFont &f)
{
    auto tmp = applyStyles(settings().m_font, m_c->opts());

    if (f.bold()) {
        tmp.setBold(true);
    }

    if (f.pointSize() > 0) {
        tmp.setPointSize(f.pointSize());
    } else {
        tmp.setPixelSize(f.pixelSize());
    }

    InlineBlock::updateFont(tmp);

    calcGeometry();
}

int InlineCode::baseline() const
{
    return QFontMetrics(font()).ascent() + 1;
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

void InlineCode::draw(QPainter &p)
{
    p.save();
    p.setFont(font());
    p.setPen(Qt::NoPen);
    const auto isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);

    if (isLink() && settings().m_colors.m_enabled) {
        p.setBrush(blendColors(parentWidget()->palette().color(isDark ? QPalette::Midlight : QPalette::Mid),
                               settings().m_colors.m_linkColor));
    } else {
        p.setBrush(parentWidget()->palette().color(isDark ? QPalette::Midlight : QPalette::Mid));
    }

    p.drawRoundedRect(rect().adjusted(0, 1, 0, -1), s_margin, s_margin);

    if (isLink() && settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_linkColor);
    } else {
        p.setPen(parentWidget()->palette().color(QPalette::Text));
    }

    p.drawText(rect(), Qt::AlignCenter, m_c->text());
    p.restore();
}

} /* namespace MdEditor */
