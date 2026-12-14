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
// CanBeLink
//

//! Base for that that can be a link.
class CanBeLink : public BlockBase
{
    Q_OBJECT

public:
    CanBeLink(const Settings &s,
              MD::Link *l,
              QWidget *parent);
    ~CanBeLink() override;

    //! \return Whether this is a link?
    bool isLink() const;

private:
    Q_DISABLE_COPY(CanBeLink)

    MD::Link *m_l = nullptr;
}; // class CanBeLink

} /* namespace MdEditor */
