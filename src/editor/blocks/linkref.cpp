/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "linkref.h"
#include "../settings.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QPainter>

namespace MdEditor
{

//
// LinkRef
//

LinkRef::LinkRef(const Settings &s,
                 MD::Link *l,
                 QThread *thread,
                 const EditorStuff &editor,
                 Block *parentBlock,
                 QSharedPointer<MD::Document> doc,
                 QWidget *parentWidget,
                 BlocksPane *pane)
    : Block(s,
            false,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_l(l)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    if (m_l) {
        m_text = QStringLiteral("[%1]: %2").arg(m_l->text(), m_l->url());
    }
}

LinkRef::~LinkRef() = default;

QSize LinkRef::minimumSizeHint() const
{
    const auto fm = fontMetrics();

    return QSize(fm.averageCharWidth(), fm.lineSpacing());
}

MD::Item *LinkRef::mdItem() const
{
    return m_l;
}

void LinkRef::updateFont(const QFont &)
{
    Block::updateFont(settings().m_font);
}

void LinkRef::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_htmlColor);
    } else {
        p.setPen(palette().color(QPalette::Text));
    }

    const auto r = contentsRect();
    p.drawText(r.x(), r.y() + fontMetrics().ascent(), m_text);
}

} /* namespace MdEditor */
