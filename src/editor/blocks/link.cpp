/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "link.h"

namespace MdEditor
{

//
// CanBeLink
//

CanBeLink::CanBeLink(const Settings &s,
                     MD::Link *l,
                     QWidget *parent)
    : BlockBase(s,
                parent)
    , m_l(l)
{
}

CanBeLink::~CanBeLink() = default;

bool CanBeLink::isLink() const
{
    return m_l != nullptr;
}

} /* namespace MdEditor */
