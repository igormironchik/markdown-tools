/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt  include.
#include <QFont>

namespace MdEditor
{

//! Apply styles to font.
QFont applyStyles(const QFont &f,
                  int styles);

//! \return Spacing between blocks.
int spacingBetweenBlocks(const QFont &f);

} /* namespace MdEditor */
