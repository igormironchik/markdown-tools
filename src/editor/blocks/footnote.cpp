/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnote.h"

namespace MdEditor
{

//
// Footnote
//

Footnote::Footnote(QWidget *parent)
    : BlocksCollection(parent)
{
}

Footnote::~Footnote() = default;

} /* namespace MdEditor */
