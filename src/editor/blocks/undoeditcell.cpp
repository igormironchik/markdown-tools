/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "undoeditcell.h"

namespace MdEditor
{

//
// UndoEditCell
//

UndoEditCell::UndoEditCell(QUndoCommand *parent)
    : QUndoCommand(QObject::tr("Edit Cell"),
                   parent)
{
}

UndoEditCell::~UndoEditCell() = default;

void UndoEditCell::redo()
{
}

void UndoEditCell::undo()
{
}

} /* namespace MdEditor */
