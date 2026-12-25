/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

QT_BEGIN_NAMESPACE
class QGridLayout;
QT_END_NAMESPACE

namespace MD
{

class Table;

}

namespace MdEditor
{

class TableCell;

//
// Table
//

//! Table.
class Table : public Block
{
    Q_OBJECT

public:
    Table(const Settings &s,
          MD::Table *t,
          QThread *thread,
          bool useHandle,
          const EditorStuff &editor,
          Block *parentBlock,
          QSharedPointer<MD::Document> doc,
          QWidget *parentWidget,
          BlocksPane *pane);
    ~Table() override;

    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;

    MD::Item *mdItem() const override;

    void insertCell(TableCell *c,
                    int row,
                    int column);

private:
    Q_DISABLE_COPY(Table)

    MD::Table *m_t = nullptr;
    QGridLayout *m_layout = nullptr;
}; // class Table

} /* namespace MdEditor */
