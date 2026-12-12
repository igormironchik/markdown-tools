/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "code.h"

namespace MdEditor
{

//
// Code
//

Code::Code(const Settings &s,
           MD::Code *c,
           QWidget *parent)
    : BlockBase(s,
                parent)
    , m_c(c)
{
}

Code::~Code() = default;

} /* namespace MdEditor */
