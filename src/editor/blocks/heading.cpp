/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "heading.h"
#include "paragraphlayout.h"

namespace MdEditor
{

//
// Heading
//

Heading::Heading(const Settings &s,
                 MD::Heading *h,
                 QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new ParagraphLayout,
                       true)
    , m_h(h)
{
}

Heading::~Heading() = default;

} /* namespace MdEditor */
