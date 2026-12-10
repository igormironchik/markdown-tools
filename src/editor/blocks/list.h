/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MD
{

class List;

}

namespace MdEditor
{

//
// List
//

//! List.
class List : public BlocksCollection
{
    Q_OBJECT

public:
    List(MD::List *l,
         QWidget *parent);
    ~List() override;

private:
    Q_DISABLE_COPY(List)

    MD::List *m_l = nullptr;
}; // class List

} /* namespace MdEditor */
