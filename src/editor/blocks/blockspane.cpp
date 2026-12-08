/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "blockbase.h"

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(QWidget *parent)
    : QWidget(parent)
{
}

BlocksPane::~BlocksPane() = default;

void BlocksPane::appendBlock(BlockBase *child)
{
    child->setParent(this);
    m_children.append(child);
}

void BlocksPane::insertBlockAt(qsizetype idx,
                               BlockBase *child)
{
    child->setParent(this);
    m_children.insert(idx, child);
}

BlockBase *BlocksPane::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    ret->setParent(nullptr);

    return ret;
}

qsizetype BlocksPane::blockIndex(BlockBase *child)
{
    return m_children.indexOf(child);
}

} /* namespace MdEditor */
