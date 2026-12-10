/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "table.h"

namespace MdEditor
{

//
// Table
//

Table::Table(QWidget *parent)
    : BlocksCollection(parent)
{
}

Table::~Table() = default;

} /* namespace MdEditor */
