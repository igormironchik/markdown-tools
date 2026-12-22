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
                     QWidget *parent,
                     QThread *thread,
                     bool useHandle,
                     const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       nullptr,
                       useHandle,
                       thread,
                       editor)
    , m_p(p)
    , m_layout(new ParagraphLayout)
{
    setChildrenLayout(m_layout, m_layout);

    connect(m_layout, &ParagraphLayout::firstBaselineChanged, this, &Paragraph::firstBaselineChanged);
}

Paragraph::~Paragraph() = default;

int Paragraph::firstBaseline() const
{
    return m_layout->firstBaseline();
}

} /* namespace MdEditor */
