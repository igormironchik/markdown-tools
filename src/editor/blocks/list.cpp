/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "list.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// List
//

List::List(MD::List *l,
           QWidget *parent)
    : BlocksCollection(parent, new QVBoxLayout, true)
    , m_l(l)
{
}

List::~List() = default;

} /* namespace MdEditor */
