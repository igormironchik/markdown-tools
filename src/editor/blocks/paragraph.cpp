/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "paragraph.h"
#include "paragraphlayout.h"

namespace MdEditor
{

//
// Paragraph
//

Paragraph::Paragraph(const Settings &s,
                     MD::Paragraph *p,
                     QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new ParagraphLayout,
                       true)
    , m_p(p)
{
}

Paragraph::~Paragraph() = default;

} /* namespace MdEditor */
