/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md4qt include.
#include <md4qt/src/doc.h>

namespace MdEditor
{

//! Replace item.
std::pair<MD::Block *,
          qsizetype>
replace(QSharedPointer<MD::Document> doc,
        MD::Item *oldItem,
        QSharedPointer<MD::Item> newItem);

} /* namespace MdEditor */
