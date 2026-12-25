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
             QThread *thread,
             bool useHandle,
             const EditorStuff &editor,
             Block *parentBlock,
             QSharedPointer<MD::Document> doc,
             QWidget *parentWidget,
             BlocksPane *pane)
    : Block(s,
            useHandle,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_t(t)
    , m_layout(new QGridLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
}

Table::~Table() = default;

QSize Table::minimumSizeHint() const
{
    return m_layout->sizeHint();
}

QSize Table::sizeHint() const
{
    return minimumSizeHint();
}

MD::Item *Table::mdItem() const
{
    return m_t;
}

void Table::insertCell(TableCell *c,
                       int row,
                       int column)
{
    m_layout->addWidget(c, row, column);

    Block::appendBlock(c);
}

} /* namespace MdEditor */
