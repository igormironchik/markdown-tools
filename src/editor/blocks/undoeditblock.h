/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"
#include "itemreplacer.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QUndoCommand>

namespace MdEditor
{

class Settings;

//
// UndoEditBlock
//

//! Undo block edition command.
class UndoEditBlock : public QUndoCommand
{
public:
    UndoEditBlock(QHash<MD::Item *,
                        Block *> &hash,
                  BlocksPane *blocksPane,
                  QSharedPointer<MD::Document> doc,
                  const EditorStuff &editor,
                  const Settings &settings,
                  QThread *thread,
                  QSharedPointer<MD::Document> collectFrom,
                  const QString &wd,
                  QUndoCommand *parent = nullptr);
    ~UndoEditBlock() override;

    void redo() override;
    void undo() override;

private:
    Q_DISABLE_COPY(UndoEditBlock)

    QHash<MD::Item *, Block *> &m_hash;
    BlocksPane *m_blocksPane = nullptr;
    QSharedPointer<MD::Document> m_doc;
    EditorStuff m_editor;
    const Settings &m_settings;
    QThread *m_thread = nullptr;
    QSharedPointer<MD::Document> m_collectFrom;
    QString m_wd;
    QSharedPointer<MD::Item> m_oldItem;
    Indexes m_idxs;
}; // class UndoEditBlock

} /* namespace MdEditor */
