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
              QWidget *parent);
    ~Paragraph() override;

private:
    Q_DISABLE_COPY(Paragraph)

    MD::Paragraph *m_p = nullptr;
}; // class Paragraph

} /* namespace MdEditor */
