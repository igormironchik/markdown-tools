/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "undoeditblock.h"
#include "blockscollector.h"
#include "blockspane.h"
#include "itemreplacer.h"

namespace MdEditor
{

//
// UndoEditBlock
//

UndoEditBlock::UndoEditBlock(QHash<MD::Item *,
                                   Block *> &hash,
                             BlocksPane *blocksPane,
                             QSharedPointer<MD::Document> doc,
                             const EditorStuff &editor,
                             const Settings &settings,
                             QThread *thread,
                             QSharedPointer<MD::Document> collectFrom,
                             const QString &wd,
                             QUndoCommand *parent)
    : QUndoCommand(QObject::tr("Edit Block"),
                   parent)
    , m_hash(hash)
    , m_blocksPane(blocksPane)
    , m_doc(doc)
    , m_editor(editor)
    , m_settings(settings)
    , m_thread(thread)
    , m_collectFrom(collectFrom)
    , m_wd(wd)
{
}

UndoEditBlock::~UndoEditBlock() = default;

void processHeading(QSharedPointer<MD::Document> doc,
                    QSharedPointer<MD::Item> item)
{
    if (item->type() == MD::ItemType::Heading) {
        auto headings = doc->labeledHeadings();

        const auto h = item.staticCast<MD::Heading>();

        for (const auto &l : std::as_const(h->labelVariants())) {
            headings.insert(l, h);
        }

        doc->setLabeledHeadings(headings);
    }
}

void undoHeading(QSharedPointer<MD::Document> doc,
                    QSharedPointer<MD::Item> item)
{
    if (item->type() == MD::ItemType::Heading) {
        auto headings = doc->labeledHeadings();

        const auto h = item.staticCast<MD::Heading>();

        for (const auto &l : std::as_const(h->labelVariants())) {
            headings.remove(l);
        }

        doc->setLabeledHeadings(headings);
    }
}

void UndoEditBlock::redo()
{
    if (m_oldItem && m_idxs.m_idxs.isEmpty()) {
        return;
    }

    Block *parent = nullptr;

    if (!m_oldItem) {
        m_idxs = findIndexes(m_doc, m_editor.m_current);
        m_oldItem = m_editor.m_current->clone(m_doc.get());
        parent = findParentBlock(m_idxs, m_blocksPane, m_doc);
        m_editor.m_current = nullptr;
        m_editor.m_parent = nullptr;
    } else {
        parent = findParentBlock(m_idxs, m_blocksPane, m_doc);
        parent->takeBlockAt(m_idxs.m_idxs.back())->deleteLater();
    }

    auto p = replace(m_doc, m_collectFrom->items().at(1), m_idxs);

    m_hash.remove(p.m_current);

    for (auto i = 2; i < m_collectFrom->items().size(); ++i) {
        processHeading(m_doc, m_collectFrom->items().at(i));
        p.m_parent->insertItem(m_idxs.m_idxs.back() + i - 1, m_collectFrom->items().at(i));
    }

    BlocksCollector c;
    c.collect(m_hash,
              m_settings,
              m_doc,
              m_blocksPane,
              parent,
              m_thread,
              m_editor,
              m_collectFrom,
              m_editor.m_idx,
              m_wd);
}

void UndoEditBlock::undo()
{
    auto p = replace(m_doc, m_oldItem, m_idxs);

    auto parent = findParentBlock(m_idxs, m_blocksPane, m_doc);
    parent->takeBlockAt(m_idxs.m_idxs.back())->deleteLater();
    m_hash.remove(p.m_current);

    auto items = p.m_parent->items();

    for (auto i = 2; i < m_collectFrom->items().size(); ++i) {
        undoHeading(m_doc, m_collectFrom->items().at(i));
        m_hash.remove(items.at(m_idxs.m_idxs.back() + 1).get());
        parent->takeBlockAt(m_editor.m_idx)->deleteLater();
        items.removeAt(m_idxs.m_idxs.back() + 1);
    }

    p.m_parent->setItems(items);

    auto doc = QSharedPointer<MD::Document>::create();
    doc->appendItem(m_oldItem);

    BlocksCollector c;
    c.collect(m_hash,
              m_settings,
              m_doc,
              m_blocksPane,
              parent,
              m_thread,
              m_editor,
              doc,
              m_editor.m_idx,
              m_wd);
}

} /* namespace MdEditor */
