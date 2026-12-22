/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

QT_BEGIN_NAMESPACE
class QLayout;
class QHBoxLayout;
QT_END_NAMESPACE

namespace MdEditor
{

class BlockBase;
class Handle;

//
// BlocksCollection
//

//! Interface for collection of blocks.
class BlocksCollection : public BlockBase
{
protected:
    BlocksCollection(const Settings &s,
                     QWidget *parent,
                     QLayout *l,
                     bool useHandle,
                     QThread *thread,
                     const EditorStuff &editor);

public:
    ~BlocksCollection() override;

    //! Append child block.
    virtual void appendBlock(BlockBase *child);
    //! Insert the block at the given position.
    virtual void insertBlockAt(qsizetype idx,
                               BlockBase *child);
    //! Take the block at the give position.
    //! Caller takes ownership of the returned block.
    virtual BlockBase *takeBlockAt(qsizetype idx);
    //! \return Index of the block.
    virtual qsizetype blockIndex(BlockBase *child);
    //! \return Children.
    virtual QVector<BlockBase *> &childrenBlocks();
    //! \return Children.
    virtual const QVector<BlockBase *> &childrenBlocks() const;

    //! Insert children layout in UI just.
    virtual void setChildrenLayout(QLayout *l,
                                   QLayout *forAppending);

    void init() override;
    int firstBaseline() const override;
    void updateWorkingDir(const QString &wd) override;

    //! \return Children layout.
    virtual QLayout *childrenLayout() const;

protected:
    void enterEvent(QEnterEvent *e) override;
    void leaveEvent(QEvent *e) override;

private:
    void setBaseLayout(QLayout *l);

private:
    Q_DISABLE_COPY(BlocksCollection)

    QVector<BlockBase *> m_children;
    QLayout *m_childrenLayout = nullptr;
    QHBoxLayout *m_layout = nullptr;
    QLayout *m_baseLayout = nullptr;
    Handle *m_handle = nullptr;
    int m_cachedW = 0;
    int m_cachedH = 0;
}; // class BlocksCollection

} /* namespace MdEditor */
