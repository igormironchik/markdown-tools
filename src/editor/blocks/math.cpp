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

Math::Math(const Settings &s,
           MD::Math *m,
           QWidget *parent,
           MD::Link *inLink,
           QThread *thread)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread)
    , m_m(m)
{
}

Math::~Math() = default;

} /* namespace MdEditor */
