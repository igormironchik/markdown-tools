/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

namespace MD
{

class Code;

}

namespace MdEditor
{

//
// InlineCode
//

//! Inline code.
class InlineCode : public InlineBlock
{
public:
    InlineCode(const Settings &s,
               MD::Code *c,
               MD::Link *inLink,
               QThread *thread,
               QWidget *parent);
    ~InlineCode() override;

    void updateFont(const QFont &font) override;
    int baseline() const override;
    void draw(QPainter &p,
              bool highlightLink) override;
    QSize size() const override;

private:
    void calcGeometry();

private:
    QSize m_size;
    MD::Code *m_c = nullptr;
}; // class InlineCode

} /* namespace MdEditor */
