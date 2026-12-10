/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// ListItem
//

ListItem::ListItem(MD::ListItem *li,
                   QWidget *parent)
    : BlocksCollection(parent, new QVBoxLayout, true)
    , m_li(li)
{
}

ListItem::~ListItem() = default;

} /* namespace MdEditor */
