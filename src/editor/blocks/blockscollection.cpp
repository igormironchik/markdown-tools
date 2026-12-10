/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollection.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// BlocksCollection
//

BlocksCollection::BlocksCollection(QWidget *parent, bool enableHandle)
    : BlockBase(parent, enableHandle)
    , m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
}

BlocksCollection::~BlocksCollection() = default;

void BlocksCollection::appendBlock(BlockBase *child)
{
    child->setParent(this);
    m_children.append(child);
    m_layout->addWidget(child);

    adjustSize();
    update();
}

void BlocksCollection::insertBlockAt(qsizetype idx,
                               BlockBase *child)
{
    child->setParent(this);
    m_children.insert(idx, child);
    m_layout->insertWidget(idx, child);

    adjustSize();
    update();
}

BlockBase *BlocksCollection::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    m_layout->removeWidget(ret);
    ret->setParent(nullptr);

    adjustSize();
    update();

    return ret;
}

qsizetype BlocksCollection::blockIndex(BlockBase *child)
{
    return m_children.indexOf(child);
}

QVector<BlockBase *> &BlocksCollection::childrenBlocks()
{
    return m_children;
}

const QVector<BlockBase *> &BlocksCollection::childrenBlocks() const
{
    return m_children;
}


int BlocksCollection::heightForWidth(int w) const
{
    int h = 0;

    for (const auto &c : std::as_const(childrenBlocks())) {
        h += c->heightForWidth(w);
    }

    return h;
}

} /* namespace MdEditor */
