/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

namespace MD
{

class Blockquote;

}

namespace MdEditor
{

//
// Blockquote
//

//! Blockquote.
class Blockquote : public Block
{
    Q_OBJECT

public:
    Blockquote(const Settings &s,
               MD::Blockquote *b,
               QThread *thread,
               const EditorStuff &editor,
               Block *parentBlock,
               QSharedPointer<MD::Document> doc,
               QWidget *parentWidget,
               BlocksPane *pane);
    ~Blockquote() override;

    MD::Item *mdItem() const override;

protected:
    void paintEvent(QPaintEvent *e) override;

private:
    Q_DISABLE_COPY(Blockquote)

    MD::Blockquote *m_b = nullptr;
}; // class Blockquote

} /* namespace MdEditor */
