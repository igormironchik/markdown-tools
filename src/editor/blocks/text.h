/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class Text;

}

namespace MdEditor
{

//
// Text
//

//! Text.
class Text : public BlockBase
{
    Q_OBJECT

public:
    Text(MD::Text *t,
         QWidget *parent);
    ~Text() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(Text)

    MD::Text *m_t = nullptr;
}; // class Text

} /* namespace MdEditor */
