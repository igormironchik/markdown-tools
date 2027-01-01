/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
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

void InlineRawHtml::draw(QPainter &p,
                         bool highlightLink)
{
    p.save();
    p.setBrush(Qt::NoBrush);
    p.setFont(font());

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_htmlColor);
    } else {
        p.setPen(parentWidget()->palette().color(QPalette::Text));
    }

    auto y = baseline();
    auto lh = QFontMetrics(font()).lineSpacing();

    for (auto i = 0; i < m_lines.size(); ++i) {
        p.drawText(rect().x(), y + rect().y(), m_lines[i]);
        y += lh;
    }

    drawUnderline(p, highlightLink);
    p.restore();
}

MD::Item *InlineRawHtml::mdItem() const
{
    return m_h;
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
                 Block *parentBlock,
                 QSharedPointer<MD::Document> doc,
                 QWidget *parentWidget,
                 BlocksPane *pane)
    : Block(s,
            true,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_widget(s,
               h,
               nullptr,
               thread,
               this)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

RawHtml::~RawHtml() = default;

void RawHtml::updateFont(const QFont &f)
{
    m_widget.updateFont(settings().m_font);

    updateGeometry();
}

MD::Item *RawHtml::mdItem() const
{
    return m_widget.mdItem();
}

QSize RawHtml::minimumSizeHint() const
{
    return QSize(m_widget.size().width(), std::max(m_widget.size().height(), fontMetrics().lineSpacing()));
}

void RawHtml::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);

    auto r = m_widget.rect();
    r.moveLeft(contentsMargins().left());
    m_widget.setRect(r);
    m_widget.draw(p, false);
}

} /* namespace MdEditor */
