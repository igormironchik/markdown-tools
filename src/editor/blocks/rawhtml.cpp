/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "rawhtml.h"
#include "../settings.h"
#include "const.h"

// md4qt include.
#include <md4qt/src/constants.h>
#include <md4qt/src/doc.h>

// Qt include.
#include <QPainter>
#include <QPalette>

namespace MdEditor
{

//
// InlineRawHtml
//

InlineRawHtml::InlineRawHtml(const Settings &s,
                             MD::RawHtml *h,
                             bool alone,
                             QWidget *parent,
                             MD::Link *inLink)
    : InlineBlock(s,
                  inLink,
                  parent)
    , m_h(h)
    , m_alone(alone)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

InlineRawHtml::~InlineRawHtml() = default;

int InlineRawHtml::baseline() const
{
    return fontMetrics().ascent();
}

void InlineRawHtml::updateFont(const QFont &f)
{
    setFont(f);

    calcGeometry();
}

QSize InlineRawHtml::sizeHint() const
{
    return minimumSizeHint();
}

QSize InlineRawHtml::minimumSizeHint() const
{
    return QSize(m_width, m_height);
}

void InlineRawHtml::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setBrush(Qt::NoBrush);

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_htmlColor);
    } else {
        p.setPen(palette().color(QPalette::Text));
    }

    QTextOption option;
    option.setAlignment(Qt::AlignTop | Qt::AlignLeft);
    option.setWrapMode(m_alone ? QTextOption::NoWrap : QTextOption::WordWrap);
    static const int tabSpaces = 4;
    option.setTabStopDistance(tabSpaces * p.fontMetrics().horizontalAdvance(' '));

    p.drawText(QRectF(rect()), m_h->text(), option);
}

void InlineRawHtml::calcGeometry()
{
    const auto fm = fontMetrics();
    const auto lines = m_h->text().split(MD::s_newLineChar, Qt::KeepEmptyParts);
    const auto lineHeight = fm.lineSpacing();
    m_width = -1;

    for (const auto &l : lines) {
        m_width = std::max(m_width, fm.horizontalAdvance(l));
    }

    m_height = lines.size() * lineHeight + s_margin;

    updateGeometry();
}

//
// RawHtml
//

RawHtml::RawHtml(const Settings &s,
                 MD::RawHtml *h,
                 QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new QHBoxLayout,
                       true)
    , m_widget(new InlineRawHtml(s,
                                 h,
                                 false,
                                 this,
                                 nullptr))
{
    m_widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    appendBlock(m_widget);
}

RawHtml::~RawHtml() = default;

} /* namespace MdEditor */
