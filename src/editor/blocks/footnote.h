/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
    explicit Footnote(QWidget *parent);
    ~Footnote() override;

private:
    Q_DISABLE_COPY(Footnote)
}; // class Footnote

} /* namespace MdEditor */
