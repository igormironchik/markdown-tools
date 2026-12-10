/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "horizontalline.h"

namespace MdEditor
{

//
// HorizontalLine
//

HorizontalLine::HorizontalLine(MD::HorizontalLine *hl,
                               QWidget *parent)
    : BlockBase(parent)
    , m_hl(hl)
{
}

HorizontalLine::~HorizontalLine() = default;

} /* namespace MdEditor */
