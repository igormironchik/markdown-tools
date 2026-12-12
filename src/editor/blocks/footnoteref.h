/*
    SPDX-FileCopyrightFootnoteRef: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class FootnoteRef;

}

namespace MdEditor
{

//
// FootnoteRef
//

//! FootnoteRef.
class FootnoteRef : public BlockBase
{
    Q_OBJECT

public:
    FootnoteRef(const Settings &s,
                MD::FootnoteRef *t,
                QWidget *parent);
    ~FootnoteRef() override;

private:
    Q_DISABLE_COPY(FootnoteRef)

    MD::FootnoteRef *m_t = nullptr;
}; // class FootnoteRef

} /* namespace MdEditor */
