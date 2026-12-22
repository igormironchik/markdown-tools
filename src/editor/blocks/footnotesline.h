/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MdEditor
{

//
// FootnotesLine
//

//! Footnotes line
class FootnotesLine : public BlocksCollection
{
    Q_OBJECT

public:
    FootnotesLine(const Settings &s,
                  QWidget *parent,
                  QThread *thread,
                  bool useHandle,
                  const EditorStuff &editor);
    ~FootnotesLine() override;

private:
    Q_DISABLE_COPY(FootnotesLine)
}; // class FootnotesLine

} /* namespace MdEditor */
