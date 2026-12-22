/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/syntax.h>

namespace MD
{

class Code;

}

namespace MdEditor
{

//
// Code
//

//! Code.
class Code : public BlocksCollection
{
    Q_OBJECT

public:
    Code(const Settings &s,
         MD::Code *c,
         QWidget *parent,
         QThread *thread,
         const EditorStuff &editor);
    ~Code() override;

private:
    Q_DISABLE_COPY(Code)
}; // class Code

} /* namespace MdEditor */
