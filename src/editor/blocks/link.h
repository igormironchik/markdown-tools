/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Link;

}

namespace MdEditor
{

//
// Link
//

//! Link.
class Link : public BlockBase
{
    Q_OBJECT

public:
    Link(const Settings &s,
         MD::Link *l,
         QWidget *parent);
    ~Link() override;

private:
    Q_DISABLE_COPY(Link)

    MD::Link *m_l = nullptr;
}; // class Link

} /* namespace MdEditor */
