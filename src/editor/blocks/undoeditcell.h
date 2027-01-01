/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QUndoCommand>

namespace MdEditor
{

//
// UndoEditCell
//

//! Undo cell edition command.
class UndoEditCell : public QUndoCommand
{
public:
    UndoEditCell(QUndoCommand *parent = nullptr);
    ~UndoEditCell() override;

    void redo() override;
    void undo() override;

private:
    Q_DISABLE_COPY(UndoEditCell)
}; // class UndoEditCell

} /* namespace MdEditor */
