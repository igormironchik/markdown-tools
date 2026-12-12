/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "rawhtml.h"

namespace MdEditor
{

//
// RawHtml
//

RawHtml::RawHtml(const Settings &s,
                 MD::RawHtml *h,
                 QWidget *parent)
    : BlockBase(s,
                parent)
    , m_h(h)
{
}

RawHtml::~RawHtml() = default;

} /* namespace MdEditor */
