/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "tablecell.h"
#include "paragraphlayout.h"

namespace MdEditor
{

//
// TableCell
//

TableCell::TableCell(MD::TableCell *tc,
                     QWidget *parent)
    : BlocksCollection(parent,
                       new ParagraphLayout,
                       false)
    , m_tc(tc)
{
}

TableCell::~TableCell() = default;

} /* namespace MdEditor */
