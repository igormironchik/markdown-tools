/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "image.h"

namespace MdEditor
{

//
// Image
//

Image::Image(const Settings &s,
             MD::Image *i,
             QWidget *parent,
             MD::Link *inLink)
    : InlineBlock(s,
                  inLink,
                  parent)
    , m_i(i)
{
}

Image::~Image() = default;

} /* namespace MdEditor */
