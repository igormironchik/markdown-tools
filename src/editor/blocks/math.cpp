/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "math.h"

namespace MdEditor
{

//
// Math
//

Math::Math(MD::Math *m,
           QWidget *parent)
    : BlockBase(parent)
    , m_m(m)
{
}

Math::~Math() = default;

} /* namespace MdEditor */
