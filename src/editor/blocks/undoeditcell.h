/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "itemreplacer.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QUndoCommand>

namespace MdEditor
{

class Settings;

//
// UndoEditCell
//

//! Undo cell edition command.
class UndoEditCell : public QUndoCommand
{
public:
    UndoEditCell(const Settings &settings,
                 QSharedPointer<MD::Document> doc,
                 BlocksPane *blocksPane,
                 int row,
                 int column,
                 MD::Table *table,
                 QThread *thread,
                 QSharedPointer<MD::Document> collectFrom,
                 const QString &wd,
                 QUndoCommand *parent = nullptr);
    ~UndoEditCell() override;

    void redo() override;
    void undo() override;

private:
    void changeCellContentTo(MD::Block *p);

private:
    Q_DISABLE_COPY(UndoEditCell)

    const Settings &m_settings;
    QSharedPointer<MD::Document> m_doc;
    QSharedPointer<MD::TableCell> m_oldCell;
    int m_row;
    int m_column;
    MD::Table *m_table;
    BlocksPane *m_blocksPane;
    QThread *m_thread;
    QSharedPointer<MD::Document> m_collectFrom;
    QString m_wd;
    Indexes m_idxs;
}; // class UndoEditCell

} /* namespace MdEditor */
