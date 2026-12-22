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
                     QThread *thread,
                     bool useHandle,
                     const EditorStuff &editor,
                     QWidget *parent)
    : Block(s,
            useHandle,
            thread,
            editor,
            parent)
    , m_p(p)
{
    // connect(m_layout, &ParagraphLayout::firstBaselineChanged, this, &Paragraph::firstBaselineChanged);
}

Paragraph::~Paragraph() = default;

int Paragraph::firstBaseline() const
{
    return m_layout.firstBaseline();
}

void Paragraph::addBlock(QSharedPointer<InlineBlock> b)
{
    m_layout.addBlock(b);
}

int Paragraph::count() const
{
    return m_layout.count();
}

InlineBlock *Paragraph::blockAt(int index) const
{
    return m_layout.blockAt(index);
}

void Paragraph::paintEvent(QPaintEvent *)
{
}

} /* namespace MdEditor */
