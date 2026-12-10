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

Paragraph::Paragraph(MD::Paragraph *p,
                     QWidget *parent)
    : BlocksCollection(parent,
                       new ParagraphLayout,
                       true)
    , m_p(p)
{
}

Paragraph::~Paragraph() = default;

int Paragraph::heightForWidth(int w) const
{
    return BlockBase::heightForWidth(w);
}

} /* namespace MdEditor */
