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
// List
//

//! List.
class List : public BlocksCollection
{
    Q_OBJECT

public:
    explicit List(QWidget *parent);
    ~List() override;

private:
    Q_DISABLE_COPY(List)
}; // class List

} /* namespace MdEditor */
