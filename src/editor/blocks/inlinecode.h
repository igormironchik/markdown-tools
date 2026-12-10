/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Code;

}

namespace MdEditor
{

//
// InlineCode
//

//! InlineCode.
class InlineCode : public BlockBase
{
    Q_OBJECT

public:
    InlineCode(MD::Code *c,
               QWidget *parent);
    ~InlineCode() override;

private:
    Q_DISABLE_COPY(InlineCode)

    MD::Code *m_c = nullptr;
}; // class InlineCode

} /* namespace MdEditor */
