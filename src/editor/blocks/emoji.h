/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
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
    Q_OBJECT

public:
    Emoji(const Settings &s,
          MdPdf::EmojiItem *i,
          QWidget *parent,
          MD::Link *inLink,
          QThread *thread,
          const EditorStuff &editor);
    ~Emoji() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    int baseline() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(Emoji)

    MdPdf::EmojiItem *m_i = nullptr;
}; // class Emoji

} /* namespace MdEditor */
