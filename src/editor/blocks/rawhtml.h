/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class RawHtml;

}

namespace MdEditor
{

//
// RawHtml
//

//! RawHtml.
class RawHtml : public BlockBase
{
    Q_OBJECT

public:
    RawHtml(const Settings &s,
            MD::RawHtml *h,
            QWidget *parent);
    ~RawHtml() override;

private:
    Q_DISABLE_COPY(RawHtml)

    MD::RawHtml *m_h = nullptr;
}; // class RawHtml

} /* namespace MdEditor */
