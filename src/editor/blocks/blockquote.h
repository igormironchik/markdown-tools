/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
class Blockquote : public BlocksCollection
{
    Q_OBJECT

public:
    Blockquote(const Settings &s,
               MD::Blockquote *b,
               QWidget *parent,
               QThread *thread,
               const EditorStuff &editor);
    ~Blockquote() override;

    void updateFont(const QFont &f) override;

private:
    Q_DISABLE_COPY(Blockquote)

    MD::Blockquote *m_b = nullptr;
}; // class Blockquote

} /* namespace MdEditor */
