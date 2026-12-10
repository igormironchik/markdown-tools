/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
    explicit Blockquote(QWidget *parent);
    ~Blockquote() override;

private:
    Q_DISABLE_COPY(Blockquote)
}; // class Blockquote

} /* namespace MdEditor */
