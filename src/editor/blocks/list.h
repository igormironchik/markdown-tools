/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
class List : public BlocksCollection
{
    Q_OBJECT

public:
    List(const Settings &s,
         MD::List *l,
         QWidget *parent,
         QThread *thread,
         bool useHandle,
         const EditorStuff &editor);
    ~List() override;

    //! Append child block.
    void appendBlock(BlockBase *child) override;

    void init() override;
    void updateFont(const QFont &f) override;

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
