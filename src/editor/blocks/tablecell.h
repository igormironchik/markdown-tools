/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MD
{

class TableCell;

}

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
    TableCell(const Settings &s,
              MD::TableCell *tc,
              int row,
              int column,
              QWidget *parent,
              QThread *thread);
    ~TableCell() override;

    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(TableCell)

    MD::TableCell *m_tc = nullptr;
    int m_row;
    int m_column;
}; // class TableCell

} /* namespace MdEditor */
