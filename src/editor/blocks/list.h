/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

namespace MD
{

class List;

}

namespace MdEditor
{

//
// List
//

//! List.
class List : public Block
{
    Q_OBJECT

public:
    List(const Settings &s,
         MD::List *l,
         QThread *thread,
         bool useHandle,
         const EditorStuff &editor,
         Block *parentBlock,
         QSharedPointer<MD::Document> doc,
         QWidget *parentWidget,
         BlocksPane *pane);
    ~List() override;

    //! Append child block.
    void appendBlock(Block *child) override;

    void init() override;
    void updateFont(const QFont &f) override;
    MD::Item *mdItem() const override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

private:
    void calcMarkerWidth(int number);

private:
    Q_DISABLE_COPY(List)

    MD::List *m_l = nullptr;
    int m_width = -1;
    int m_startNumber = -1;
    int m_maxNumber = -1;
}; // class List

} /* namespace MdEditor */
