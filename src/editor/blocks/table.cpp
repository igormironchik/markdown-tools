/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "table.h"
#include "../settings.h"
#include "blockscollector.h"
#include "const.h"
#include "tablecell.h"

// md4qt include.
#include <md4qt/src/constants.h>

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

void Table::insertEditorAt(int idx)
{
    int spanR, spanC;
    m_layout->getItemPosition(idx, &m_editRow, &m_editColumn, &spanR, &spanC);

    if (m_editRow >= 0 && m_editColumn >= 0) {
        auto item = m_layout->itemAtPosition(m_editRow, m_editColumn);

        if (item) {
            m_layout->removeItem(item);
            delete item;

            m_layout->addWidget(editor().m_editorPane, m_editRow, m_editColumn);
            editor().m_editorPane->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
            editor().m_editor->show();
            editor().m_editorPane->show();
            editor().m_editor->setFocus();
            editor().m_editorPane->updateGeometry();
            updateGeometry();
        }
    }
}

void Table::removeEditor()
{
}

QString Table::prepareEdits(QString md)
{
    return md.replace(MD::s_newLineChar, MD::s_spaceChar);
}

void Table::applyEdits(QHash<MD::Item *,
                             Block *> &,
                       QSharedPointer<MD::Document> collectFrom)
{
    if (collectFrom->items().size() == 2 && collectFrom->items().at(1)->type() == MD::ItemType::Paragraph) {
        if (editor().m_cell) {
            editor().m_cell->clear();

            auto mdTableCell = static_cast<MD::TableCell *>(editor().m_cell->mdItem());
            MD::Block::Items items;
            auto p = static_cast<MD::Paragraph *>(collectFrom->items().at(1).get());

            for (auto it = p->items().cbegin(), last = p->items().cend(); it != last; ++it) {
                if ((*it)->type() != MD::ItemType::LineBreak) {
                    items.append(*it);
                }
            }

            mdTableCell->setItems(items);

            BlocksCollector c;
            c.collect(settings(),
                      editor().m_cell,
                      p,
                      workingThread());

            m_layout->removeWidget(editor().m_editorPane);
            editor().m_editorPane->setContentsMargins(0, 0, 0, 0);
            editor().m_cell->setParent(this);
            m_layout->addWidget(editor().m_cell, m_editRow, m_editColumn);
            editor().m_cell->updateFont(settings().m_blockFont);
            editor().m_cell->show();
            editor().m_cell->updateGeometry();
            m_layout->invalidate();
            m_layout->activate();

            updateGeometry();
        }
    }
}

} /* namespace MdEditor */
