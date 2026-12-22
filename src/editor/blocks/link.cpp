/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "link.h"

namespace MdEditor
{

//
// InlineBlock
//

InlineBlock::InlineBlock(const Settings &s,
                         MD::Link *l,
                         QWidget *parent,
                         QThread *thread,
                         const EditorStuff &editor)
    : BlockBase(s,
                parent,
                thread,
                editor)
    , m_l(l)
{
}

InlineBlock::~InlineBlock() = default;

bool InlineBlock::isLink() const
{
    return m_l != nullptr;
}

int InlineBlock::baseline() const
{
    return 0;
}

} /* namespace MdEditor */
