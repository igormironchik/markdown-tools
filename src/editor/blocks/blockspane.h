/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

// Qt include.
#include <QVector>
#include <QWidget>

namespace MdEditor
{

//
// BlocksPane
//

//! Pane with blocks.
class BlocksPane : public QWidget, public BlocksCollection
{
    Q_OBJECT

public:
    BlocksPane(QWidget *parent);
    ~BlocksPane() override;

    //! Append child block.
    void appendBlock(BlockBase *child) override;
    //! Insert the block at the given position.
    void insertBlockAt(qsizetype idx,
                       BlockBase *child) override;
    //! Take the block at the give position.
    //! Caller takes ownership of the returned block.
    BlockBase *takeBlockAt(qsizetype idx) override;
    //! \return Index of the block.
    qsizetype blockIndex(BlockBase *child) override;

private:
    Q_DISABLE_COPY(BlocksPane)

    QVector<BlockBase *> m_children;
}; // class BlocksPane

} /* namespace MdEditor */
