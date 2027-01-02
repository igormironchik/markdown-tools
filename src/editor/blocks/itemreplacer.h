/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QVector>

namespace MdEditor
{

class Block;
class BlocksPane;

struct Indexes {
    QVector<qsizetype> m_idxs;

    enum Collection {
        Item,
        Footnote
    };

    Collection m_collection = Item;
};

//! Find indexes to item.
Indexes findIndexes(QSharedPointer<MD::Document> doc,
                    MD::Item *oldItem);

//! \return Parent block.
Block *findParentBlock(const Indexes &idxs,
                       BlocksPane *pane,
                       QSharedPointer<MD::Document> doc);

//! \return Item.
MD::Item *findItem(const Indexes &idxs,
                   QSharedPointer<MD::Document> doc);

struct Replaced {
    MD::Block *m_parent = nullptr;
    //! \warning Deleted pointer. Use only as key value!
    MD::Item *m_current = nullptr;
};

//! Replace item.
Replaced replace(QSharedPointer<MD::Document> doc,
                 QSharedPointer<MD::Item> newItem,
                 const Indexes &idxs);

} /* namespace MdEditor */
