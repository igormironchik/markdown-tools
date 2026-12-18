/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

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
class Math : public InlineBlock
{
    Q_OBJECT

public:
    Math(const Settings &s,
         MD::Math *m,
         QWidget *parent,
         MD::Link *inLink,
         QThread *thread);
    ~Math() override;

private:
    Q_DISABLE_COPY(Math)

    MD::Math *m_m = nullptr;
}; // class Math

} /* namespace MdEditor */
