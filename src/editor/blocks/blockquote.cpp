/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockquote.h"
#include "const.h"
#include "utils.h"

// Qt include.
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

namespace MdEditor
{

//
// Blockquote
//

Blockquote::Blockquote(const Settings &s,
                       MD::Blockquote *b,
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
    , m_b(b)
{
    setContentsMargins(contentsMargins().left() + s_margin * 2, 0, 0, 0);

    initLayout();
}

Blockquote::~Blockquote() = default;

MD::Item *Blockquote::mdItem() const
{
    return m_b;
}

void Blockquote::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);
    p.setPen(Qt::NoPen);
    p.setBrush(palette().color(QPalette::Highlight));
    p.drawRect(QRect(contentsMargins().left() - s_margin * 2, 0, s_margin, height()));
}

} /* namespace MdEditor */
