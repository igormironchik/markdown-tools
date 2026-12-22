/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "table.h"
#include "../settings.h"
#include "const.h"
#include "tablecell.h"

// Qt include.
#include <QGridLayout>
#include <QPainter>

namespace MdEditor
{

//
// Table
//

Table::Table(const Settings &s,
             MD::Table *t,
             QWidget *parent,
             QThread *thread,
             bool useHandle,
             const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       nullptr,
                       useHandle,
                       thread,
                       editor)
    , m_t(t)
    , m_layout(new QGridLayout)
{
    m_layout->setSpacing(0);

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

QLayout *Table::childrenLayout() const
{
    return m_layout;
}

} /* namespace MdEditor */
