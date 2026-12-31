/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "undoeditblock.h"
#include "blockscollector.h"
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

void UndoEditBlock::redo()
{
    auto p = replace(m_doc, m_editor.m_current, m_collectFrom->items().at(1));

    if (p.first && p.second > -1) {
        for (auto i = 2; i < m_collectFrom->items().size(); ++i) {
            processHeading(m_doc, m_collectFrom->items().at(i));
            p.first->insertItem(++p.second, m_collectFrom->items().at(i));
        }

        BlocksCollector c;
        c.collect(m_hash,
                  m_settings,
                  m_doc,
                  m_blocksPane,
                  m_editor.m_parent,
                  m_thread,
                  m_editor,
                  m_collectFrom,
                  m_editor.m_idx,
                  m_wd);
    }
}

void UndoEditBlock::undo()
{
}

} /* namespace MdEditor */
