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
// Paragraph
//

//! Paragraph.
class Paragraph : public BlocksCollection
{
    Q_OBJECT

public:
    explicit Paragraph(QWidget *parent);
    ~Paragraph() override;

    int heightForWidth(int w) const override;

private:
    Q_DISABLE_COPY(Paragraph)
}; // class Paragraph

} /* namespace MdEditor */
