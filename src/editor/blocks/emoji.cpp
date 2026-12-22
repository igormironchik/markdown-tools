/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "emoji.h"

// md-pdf-include.
#include <md-pdf-lib/src/emoji.h>
#include <md-pdf-lib/src/emoji_parser.h>

// Qt include.
#include <QPainter>

namespace MdEditor
{

//
// Emoji
//

Emoji::Emoji(const Settings &s,
             MdPdf::EmojiItem *i,
             QWidget *parent,
             MD::Link *inLink,
             QThread *thread,
             const EditorStuff &editor)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread,
                  editor)
    , m_i(i)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

Emoji::~Emoji() = default;

int Emoji::baseline() const
{
    return fontMetrics().ascent();
}

QSize Emoji::sizeHint() const
{
    return minimumSizeHint();
}

QSize Emoji::minimumSizeHint() const
{
    return fontMetrics().boundingRect(s_emojiMap[m_i->emojiName()]).size();
}

void Emoji::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawText(rect(), Qt::AlignCenter, s_emojiMap[m_i->emojiName()]);
}

} /* namespace MdEditor */
