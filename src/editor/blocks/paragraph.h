/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"
#include "paragraphlayout.h"

namespace MD
{

class Paragraph;

}

namespace MdEditor
{

//
// Paragraph
//

//! Paragraph.
class Paragraph : public Block
{
    Q_OBJECT

public:
    Paragraph(const Settings &s,
              MD::Paragraph *p,
              QThread *thread,
              bool useHandle,
              const EditorStuff &editor,
              QWidget *parent);
    ~Paragraph() override;

    int firstBaseline() const override;

    void addBlock(QSharedPointer<InlineBlock> b);
    int count() const;
    InlineBlock *blockAt(int index) const;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(Paragraph)

    MD::Paragraph *m_p = nullptr;
    ParagraphLayout m_layout;
}; // class Paragraph

} /* namespace MdEditor */
