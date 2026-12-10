/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MdEditor
{

//
// ListItem
//

//! ListItem.
class ListItem : public BlocksCollection
{
    Q_OBJECT

public:
    explicit ListItem(QWidget *parent);
    ~ListItem() override;

private:
    Q_DISABLE_COPY(ListItem)
}; // class ListItem

} /* namespace MdEditor */
