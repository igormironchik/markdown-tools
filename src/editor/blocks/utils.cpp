/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "utils.h"
#include "const.h"

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QFontMetrics>

namespace MdEditor
{

QFont applyStyles(const QFont &f,
                  int styles)
{
    auto tmp = f;

    if (styles & MD::TextOption::BoldText) {
        tmp.setBold(true);
    } else if (!tmp.bold()) {
        tmp.setBold(false);
    }

    if (styles & MD::TextOption::ItalicText) {
        tmp.setItalic(true);
    } else if (!tmp.italic()) {
        tmp.setItalic(false);
    }

    if (styles & MD::TextOption::StrikethroughText) {
        tmp.setStrikeOut(true);
    } else if (!tmp.strikeOut()) {
        tmp.setStrikeOut(false);
    }

    if (styles & 8) {
    } else {
    }

    if (styles & 16) {
    } else {
    }

    if (styles & 32) {
    } else {
    }

    return tmp;
}

int spacingBetweenBlocks(const QFont &f)
{
    return qRound(QFontMetrics(f).lineSpacing() * s_spacingBetweenBlocks);
}

} /* namespace MdEditor */
