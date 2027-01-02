/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "undoeditcell.h"
#include "block.h"
#include "blockscollector.h"
#include "table.h"
#include "tablecell.h"

namespace MdEditor
{

//
// UndoEditCell
//

UndoEditCell::UndoEditCell(const Settings &settings,
                           QSharedPointer<MD::Document> doc,
                           BlocksPane *blocksPane,
                           int row,
                           int column,
                           MD::Table *table,
                           QThread *thread,
                           QSharedPointer<MD::Document> collectFrom,
                           const QString &wd,
                           QUndoCommand *parent)
    : QUndoCommand(QObject::tr("Edit Cell"),
                   parent)
    , m_settings(settings)
    , m_doc(doc)
    , m_row(row)
    , m_column(column)
    , m_table(table)
    , m_blocksPane(blocksPane)
    , m_thread(thread)
    , m_collectFrom(collectFrom)
    , m_wd(wd)
{
}

UndoEditCell::~UndoEditCell() = default;

void UndoEditCell::changeCellContentTo(MD::Block *p)
{
    auto block = findParentBlock(m_idxs, m_blocksPane, m_doc);
    auto tableBlock = static_cast<Table *>(block->childrenBlocks().at(m_idxs.m_idxs.back()));
    auto cellBlock = tableBlock->cell(m_row, m_column);

    cellBlock->clear();

    auto mdTableCell = static_cast<MD::Table *>(findItem(m_idxs, m_doc))->rows().at(m_row)->cells().at(m_column).get();

    MD::Block::Items items;

    for (auto it = p->items().cbegin(), last = p->items().cend(); it != last; ++it) {
        if ((*it)->type() != MD::ItemType::LineBreak) {
            items.append(*it);
        }
    }

    mdTableCell->setItems(items);

    BlocksCollector c;
    if (p->type() == MD::ItemType::Paragraph) {
        c.collect(
            m_settings,
            cellBlock,
            static_cast<MD::Paragraph *>(p),
            m_thread,
            m_wd);
    } else {
        c.collect(
            m_settings,
            cellBlock,
            static_cast<MD::TableCell *>(p),
            m_thread,
            m_wd);
    }
}

void UndoEditCell::redo()
{
    if (!m_oldCell) {
        m_idxs = findIndexes(m_doc, m_table);
        m_oldCell = m_table->rows().at(m_row)->cells().at(m_column)->clone(m_doc.get()).staticCast<MD::TableCell>();
        m_table = nullptr;
    }

    changeCellContentTo(static_cast<MD::Paragraph *>(m_collectFrom->items().at(1).get()));
}

void UndoEditCell::undo()
{
    changeCellContentTo(m_oldCell.get());
}

} /* namespace MdEditor */
