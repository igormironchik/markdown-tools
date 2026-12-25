/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "paragraph.h"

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
class TableCell : public Paragraph
{
    Q_OBJECT

public:
    TableCell(const Settings &s,
              MD::TableCell *tc,
              int row,
              int column,
              QThread *thread,
              const EditorStuff &editor,
              Block *parentBlock,
              QSharedPointer<MD::Document> doc,
              QWidget *parentWidget,
              BlocksPane *pane);
    ~TableCell() override;

    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;
    int heightForWidth(int w) const override;

    MD::Item *mdItem() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(TableCell)

    MD::TableCell *m_tc = nullptr;
    int m_row;
    int m_column;
}; // class TableCell

} /* namespace MdEditor */
