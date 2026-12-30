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
#include <QFontMetrics>
#include <QPainter>

namespace MdEditor
{

//
// Emoji
//

Emoji::Emoji(const Settings &s,
             MdPdf::EmojiItem *i,
             MD::Link *inLink,
             QThread *thread,
             QWidget *parent)
    : InlineBlock(s,
                  inLink,
                  thread,
                  parent)
    , m_i(i)
{
}

Emoji::~Emoji() = default;

int Emoji::baseline() const
{
    return QFontMetrics(font()).ascent();
}

QSize Emoji::size() const
{
    return m_size;
}

void Emoji::updateFont(const QFont &f)
{
    InlineBlock::updateFont(f);

    m_size = QFontMetrics(font()).boundingRect(s_emojiMap[m_i->emojiName()]).size();
}

void Emoji::draw(QPainter &p,
                 bool highlightLink)
{
    p.save();
    p.setFont(font());
    p.drawText(rect().x(), rect().y() + baseline(), s_emojiMap[m_i->emojiName()]);
    drawUnderline(p, highlightLink);
    p.restore();
}

} /* namespace MdEditor */
