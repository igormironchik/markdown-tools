/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Link;

}

namespace MdEditor
{

//
// InlineBlock
//

//! Base for that that can be a link.
class InlineBlock : public BlockBase
{
    Q_OBJECT

public:
    InlineBlock(const Settings &s,
                MD::Link *l,
                QWidget *parent,
                QThread *thread,
                const EditorStuff &editor);
    ~InlineBlock() override;

    //! \return Whether this is a link?
    bool isLink() const;
    //! \return Baseline offset from top (positive number).
    virtual int baseline() const;

private:
    Q_DISABLE_COPY(InlineBlock)

    MD::Link *m_l = nullptr;
}; // class InlineBlock

} /* namespace MdEditor */
