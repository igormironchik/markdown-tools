/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"

namespace MdEditor
{

//
// ListItem
//

ListItem::ListItem(QWidget *parent)
    : BlocksCollection(parent)
{
}

ListItem::~ListItem() = default;

} /* namespace MdEditor */
