/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "tablecell.h"

namespace MdEditor
{

//
// TableCell
//

TableCell::TableCell(QWidget *parent)
    : BlocksCollection(parent)
{
}

TableCell::~TableCell() = default;

} /* namespace MdEditor */
