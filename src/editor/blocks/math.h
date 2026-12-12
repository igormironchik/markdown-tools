/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Math;

}

namespace MdEditor
{

//
// Math
//

//! Math.
class Math : public BlockBase
{
    Q_OBJECT

public:
    Math(const Settings &s,
         MD::Math *m,
         QWidget *parent);
    ~Math() override;

private:
    Q_DISABLE_COPY(Math)

    MD::Math *m_m = nullptr;
}; // class Math

} /* namespace MdEditor */
