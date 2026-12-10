/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "inlinecode.h"

namespace MdEditor
{

//
// InlineCode
//

InlineCode::InlineCode(MD::Code *c,
                       QWidget *parent)
    : BlockBase(parent)
    , m_c(c)
{
}

InlineCode::~InlineCode() = default;

} /* namespace MdEditor */
