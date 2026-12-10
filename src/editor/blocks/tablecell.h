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
// TableCell
//

//! TableCell.
class TableCell : public BlocksCollection
{
    Q_OBJECT

public:
    explicit TableCell(QWidget *parent);
    ~TableCell() override;

private:
    Q_DISABLE_COPY(TableCell)
}; // class TableCell

} /* namespace MdEditor */
