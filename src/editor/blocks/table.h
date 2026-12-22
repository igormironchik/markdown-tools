/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
class Table : public BlocksCollection
{
    Q_OBJECT

public:
    Table(const Settings &s,
          MD::Table *t,
          QWidget *parent,
          QThread *thread,
          bool useHandle,
          const EditorStuff &editor);
    ~Table() override;

    void insertCell(TableCell *c,
                    int row,
                    int column);

    //! \return Children layout.
    QLayout *childrenLayout() const override;

private:
    Q_DISABLE_COPY(Table)

    MD::Table *m_t = nullptr;
    QGridLayout *m_layout = nullptr;
}; // class Table

} /* namespace MdEditor */
