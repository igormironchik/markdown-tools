/*
    SPDX-FileCopyrightFootnoteRef: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnoteref.h"

namespace MdEditor
{

//
// FootnoteRef
//

FootnoteRef::FootnoteRef(const Settings &s,
                         MD::FootnoteRef *t,
                         QWidget *parent,
                         MD::Link *inLink)
    : InlineBlock(s,
                  inLink,
                  parent)
    , m_t(t)
{
}

FootnoteRef::~FootnoteRef() = default;

} /* namespace MdEditor */
