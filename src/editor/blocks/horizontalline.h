/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "footnotesline.h"

namespace MD
{

class HorizontalLine;

}

namespace MdEditor
{

//
// HorizontalLine
//

//! HorizontalLine.
class HorizontalLine : public FootnotesLine
{
    Q_OBJECT

public:
    HorizontalLine(const Settings &s,
                   MD::HorizontalLine *hl,
                   QThread *thread,
                   const EditorStuff &editor,
                   Block *parentBlock,
                   QSharedPointer<MD::Document> doc,
                   QWidget *parentWidget,
                   BlocksPane *pane);
    ~HorizontalLine() override;

private:
    Q_DISABLE_COPY(HorizontalLine)

    MD::HorizontalLine *m_hl = nullptr;
}; // class HorizontalLine

} /* namespace MdEditor */
