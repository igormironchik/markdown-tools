/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MD
{

class Paragraph;

}

namespace MdEditor
{

class ParagraphLayout;

//
// Paragraph
//

//! Paragraph.
class Paragraph : public BlocksCollection
{
    Q_OBJECT

public:
    Paragraph(const Settings &s,
              MD::Paragraph *p,
              QWidget *parent,
              QThread *thread,
              bool useHandle,
              const EditorStuff &editor);
    ~Paragraph() override;

    int firstBaseline() const override;

private:
    Q_DISABLE_COPY(Paragraph)

    MD::Paragraph *m_p = nullptr;
    ParagraphLayout *m_layout = nullptr;
}; // class Paragraph

} /* namespace MdEditor */
