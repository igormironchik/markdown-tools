/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockquote.h"

namespace MdEditor
{

//
// Blockquote
//

Blockquote::Blockquote(QWidget *parent)
    : BlocksCollection(parent)
{
}

Blockquote::~Blockquote() = default;

} /* namespace MdEditor */
