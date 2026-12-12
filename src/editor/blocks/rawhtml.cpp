/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "rawhtml.h"
#include "../settings.h"

// md4qt include.
#include <md4qt/src/doc.h>
#include <md4qt/src/constants.h>

// Qt include.
#include <QPainter>
#include <QPalette>

namespace MdEditor
{

//
// RawHtml
//

RawHtml::RawHtml(const Settings &s,
                 MD::RawHtml *h,
                 QWidget *parent)
    : BlockBase(s,
                parent)
    , m_h(h)
{

}

RawHtml::~RawHtml() = default;

QSize RawHtml::sizeHint() const
{
    return minimumSizeHint();
}

QSize RawHtml::minimumSizeHint() const
{
    return QSize(m_width, m_height);
}

void RawHtml::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setBrush(Qt::NoBrush);

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_htmlColor);
    } else {
        p.setPen(palette().color(QPalette::Text));
    }

    QTextOption option;
    option.setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    option.setWrapMode(QTextOption::WordWrap);

    static const int tabSpaces = 4;
    option.setTabStopDistance(tabSpaces * p.fontMetrics().horizontalAdvance(' '));

    p.drawText(QRectF(rect()), m_h->text(), option);
}

void RawHtml::updateFont(const QFont &f)
{
    setFont(f);

    calcGeometry();
}

void RawHtml::calcGeometry()
{
    const auto fm = fontMetrics();
    const auto lines = m_h->text().split(MD::s_newLineChar, Qt::KeepEmptyParts);
    const auto lineHeight = fm.lineSpacing();
    m_width = -1;

    for (const auto &l : lines) {
        m_width = std::max(m_width, fm.horizontalAdvance(l));
    }

    m_height = lines.size() * lineHeight;

    updateGeometry();
}

} /* namespace MdEditor */
