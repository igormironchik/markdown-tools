/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "table.h"
#include "tablecell.h"

// Qt include.
#include <QGridLayout>

namespace MdEditor
{

//
// Table
//

Table::Table(MD::Table *t,
             QWidget *parent)
    : BlocksCollection(parent,
                       nullptr,
                       true)
    , m_t(t)
    , m_layout(new QGridLayout)
{
    setChildrenLayout(m_layout, nullptr);
}

Table::~Table() = default;

void Table::insertCell(TableCell *c,
                       int row,
                       int column)
{
    m_layout->addWidget(c, row, column);

    BlocksCollection::appendBlock(c);
}

} /* namespace MdEditor */
