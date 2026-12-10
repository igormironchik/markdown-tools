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
// Table
//

//! Table.
class Table : public BlocksCollection
{
    Q_OBJECT

public:
    explicit Table(QWidget *parent);
    ~Table() override;

private:
    Q_DISABLE_COPY(Table)
}; // class Table

} /* namespace MdEditor */
