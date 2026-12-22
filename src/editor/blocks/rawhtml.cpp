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
                             MD::Link *inLink,
                             QThread *thread,
                             QWidget *parent)
    : InlineBlock(s,
                  inLink,
                  thread,
                  parent)
    , m_h(h)
    , m_lines(m_h->text().split(MD::s_newLineChar,
                                Qt::KeepEmptyParts))
{
}

InlineRawHtml::~InlineRawHtml() = default;

int InlineRawHtml::baseline() const
{
    return QFontMetrics(font()).ascent();
}

void InlineRawHtml::updateFont(const QFont &f)
{
    auto tmp = settings().m_font;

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

QSize InlineRawHtml::size() const
{
    return m_size;
}

void InlineRawHtml::draw(QPainter &p)
{
    p.setBrush(Qt::NoBrush);

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_htmlColor);
    } else {
        p.setPen(parentWidget()->palette().color(QPalette::Text));
    }

    auto y = baseline();
    auto lh = QFontMetrics(font()).lineSpacing();

    for (auto i = 0; i < m_lines.size(); ++i) {
        p.drawText(0, y, m_lines[i]);
        y += lh;
    }
}

void InlineRawHtml::calcGeometry()
{
    const QFontMetrics fm(font());
    const auto lineHeight = fm.lineSpacing();
    auto width = -1;

    for (const auto &l : std::as_const(m_lines)) {
        width = std::max(width, fm.horizontalAdvance(l));
    }

    auto height = m_lines.size() * lineHeight;

    m_size = QSize(width, height);
}

//
// RawHtml
//

RawHtml::RawHtml(const Settings &s,
                 MD::RawHtml *h,
                 QThread *thread,
                 const EditorStuff &editor,
                 QWidget *parent)
    : Block(s,
            true,
            thread,
            editor,
            parent)
    , m_widget(s,
               h,
               nullptr,
               thread,
               this)
{
}

RawHtml::~RawHtml() = default;

void RawHtml::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    m_widget.draw(p);
}

} /* namespace MdEditor */
