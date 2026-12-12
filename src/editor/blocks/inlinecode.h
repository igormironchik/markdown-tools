/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Code;

}

namespace MdEditor
{

//
// InlineCode
//

//! InlineCode.
class InlineCode : public BlockBase
{
    Q_OBJECT

public:
    InlineCode(const Settings &s,
               MD::Code *c,
               QWidget *parent);
    ~InlineCode() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    void updateFont(const QFont &font) override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void calcGeometry();

private:
    Q_DISABLE_COPY(InlineCode)

    MD::Code *m_c = nullptr;
    int m_width = -1;
    int m_height;
}; // class InlineCode

} /* namespace MdEditor */
