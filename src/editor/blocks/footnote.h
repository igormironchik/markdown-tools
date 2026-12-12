/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MD
{

class Footnote;

}

namespace MdEditor
{

//
// Footnote
//

//! Footnote.
class Footnote : public BlocksCollection
{
    Q_OBJECT

public:
    Footnote(const Settings &s,
             MD::Footnote *f,
             QWidget *parent);
    ~Footnote() override;

private:
    Q_DISABLE_COPY(Footnote)

    MD::Footnote *m_f;
}; // class Footnote

} /* namespace MdEditor */
