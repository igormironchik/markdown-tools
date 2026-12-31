/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md4qt include.
#include <md4qt/src/doc.h>

namespace MdEditor
{

bool operator==(const MD::Item &i1,
                const MD::Item &i2);

bool operator==(const MD::Paragraph &p,
                const MD::TableCell &c);

bool operator!=(const MD::Item &i1,
                const MD::Item &i2);

bool operator!=(const MD::Paragraph &p,
                const MD::TableCell &c);

} /* namespace MdEditor */
