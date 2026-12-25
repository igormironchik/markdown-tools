/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "horizontalline.h"

namespace MdEditor
{

//
// HorizontalLine
//

HorizontalLine::HorizontalLine(const Settings &s,
                               MD::HorizontalLine *hl,
                               QThread *thread,
                               const EditorStuff &editor,
                               Block *parentBlock,
                               QSharedPointer<MD::Document> doc,
                               QWidget *parentWidget,
                               BlocksPane *pane)
    : FootnotesLine(s,
                    thread,
                    true,
                    editor,
                    parentBlock,
                    doc,
                    parentWidget,
                    pane)
    , m_hl(hl)
{
}

HorizontalLine::~HorizontalLine() = default;

} /* namespace MdEditor */
