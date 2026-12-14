/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "emoji.h"

namespace MdEditor
{

//
// Emoji
//

Emoji::Emoji(const Settings &s,
             MdPdf::EmojiItem *i,
             QWidget *parent,
             MD::Link *inLink)
    : CanBeLink(s,
                inLink,
                parent)
    , m_i(i)
{
}

Emoji::~Emoji() = default;

} /* namespace MdEditor */
