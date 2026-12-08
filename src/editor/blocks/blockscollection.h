/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QWidget>

namespace MdEditor
{

class BlockBase;

//
// BlocksCollection
//

//! Interface for collection of blocks.
class BlocksCollection
{
protected:
    BlocksCollection();
    virtual ~BlocksCollection();

public:
    //! Append child block.
    virtual void appendBlock(BlockBase *child) = 0;
    //! Insert the block at the given position.
    virtual void insertBlockAt(qsizetype idx,
                               BlockBase *child) = 0;
    //! Take the block at the give position.
    //! Caller takes ownership of the returned block.
    virtual BlockBase *takeBlockAt(qsizetype idx) = 0;
    //! \return Index of the block.
    virtual qsizetype blockIndex(BlockBase *child) = 0;
}; // class BlocksCollection

} /* namespace MdEditor */
