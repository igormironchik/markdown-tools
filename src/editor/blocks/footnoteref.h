/*
    SPDX-FileCopyrightFootnoteRef: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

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
class FootnoteRef : public InlineBlock
{
    Q_OBJECT

public:
    FootnoteRef(const Settings &s,
                MD::FootnoteRef *t,
                QWidget *parent,
                MD::Link *inLink);
    ~FootnoteRef() override;

private:
    Q_DISABLE_COPY(FootnoteRef)

    MD::FootnoteRef *m_t = nullptr;
}; // class FootnoteRef

} /* namespace MdEditor */
