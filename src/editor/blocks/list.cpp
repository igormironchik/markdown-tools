/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "list.h"

namespace MdEditor
{

//
// List
//

List::List(QWidget *parent)
    : BlocksCollection(parent)
{
}

List::~List() = default;

} /* namespace MdEditor */
