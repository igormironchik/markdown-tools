/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

QT_BEGIN_NAMESPACE
class QVBoxLayout;
QT_END_NAMESPACE

namespace MdEditor
{

class BlockBase;

//
// BlocksCollection
//

//! Interface for collection of blocks.
class BlocksCollection : public BlockBase
{
protected:
    BlocksCollection(QWidget *parent, bool enableHandle = true);

public:
    ~BlocksCollection() override;

    //! Append child block.
    void appendBlock(BlockBase *child);
    //! Insert the block at the given position.
    void insertBlockAt(qsizetype idx,
                               BlockBase *child);
    //! Take the block at the give position.
    //! Caller takes ownership of the returned block.
    BlockBase *takeBlockAt(qsizetype idx);
    //! \return Index of the block.
    qsizetype blockIndex(BlockBase *child);
    //! \return Children.
    QVector<BlockBase *> &childrenBlocks();
    //! \return Children.
    const QVector<BlockBase *> &childrenBlocks() const;

    int heightForWidth(int w) const override;

private:
    Q_DISABLE_COPY(BlocksCollection)

    QVector<BlockBase *> m_children;
    QVBoxLayout *m_layout = nullptr;
}; // class BlocksCollection

} /* namespace MdEditor */
