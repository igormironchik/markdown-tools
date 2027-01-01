/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

namespace MdPdf
{

class EmojiItem;

}

namespace MdEditor
{

//
// Emoji
//

//! Emoji.
class Emoji : public InlineBlock
{
public:
    Emoji(const Settings &s,
          MdPdf::EmojiItem *i,
          MD::Link *inLink,
          QThread *thread,
          QWidget *parent);
    ~Emoji() override;

    int baseline() const override;
    QSize size() const override;
    void updateFont(const QFont &font) override;
    void draw(QPainter &p,
              bool highlightLink) override;

private:
    MdPdf::EmojiItem *m_i = nullptr;
    QSize m_size = QSize(0, 0);
}; // class Emoji

} /* namespace MdEditor */
