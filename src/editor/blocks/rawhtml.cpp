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
                             QWidget *parent,
                             MD::Link *inLink,
                             QThread *thread,
                             const EditorStuff &editor)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread,
                  editor)
    , m_h(h)
    , m_lines(m_h->text().split(MD::s_newLineChar,
                                Qt::KeepEmptyParts))
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

InlineRawHtml::~InlineRawHtml() = default;

int InlineRawHtml::baseline() const
{
    return fontMetrics().ascent();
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

    setFont(tmp);

    calcGeometry();
}

int InlineRawHtml::heightForWidth(int) const
{
    return m_height;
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

    auto y = fontMetrics().ascent();
    auto lh = fontMetrics().lineSpacing();

    for (auto i = 0; i < m_lines.size(); ++i) {
        p.drawText(0, y, m_lines[i]);
        y += lh;
    }
}

void InlineRawHtml::calcGeometry()
{
    const auto fm = fontMetrics();
    const auto lineHeight = fm.lineSpacing();
    m_width = -1;

    for (const auto &l : std::as_const(m_lines)) {
        m_width = std::max(m_width, fm.horizontalAdvance(l));
    }

    m_height = m_lines.size() * lineHeight;

    updateGeometry();
}

//
// RawHtml
//

RawHtml::RawHtml(const Settings &s,
                 MD::RawHtml *h,
                 QWidget *parent,
                 QThread *thread,
                 const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       new QHBoxLayout,
                       true,
                       thread,
                       editor)
    , m_widget(new InlineRawHtml(s,
                                 h,
                                 this,
                                 nullptr,
                                 thread,
                                 editor))
{
    appendBlock(m_widget);
}

RawHtml::~RawHtml() = default;

} /* namespace MdEditor */
