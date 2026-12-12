/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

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
class HorizontalLine : public BlockBase
{
    Q_OBJECT

public:
    HorizontalLine(const Settings &s,
                   MD::HorizontalLine *hl,
                   QWidget *parent);
    ~HorizontalLine() override;

private:
    Q_DISABLE_COPY(HorizontalLine)

    MD::HorizontalLine *m_hl = nullptr;
}; // class HorizontalLine

} /* namespace MdEditor */
