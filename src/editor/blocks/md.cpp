/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "md.h"

// md4qt include.
#include <md4qt/src/constants.h>

// Qt include.
#include <QTextStream>

namespace MdEditor
{

bool operator==(const MD::Item &i1,
                const MD::Item &i2)
{
    QString s1, s2;
    QTextStream stream1(&s1);
    stream1 << i1;
    QTextStream stream2(&s2);
    stream2 << i2;

    return s1 == s2;
}

bool operator==(const MD::Paragraph &p,
                const MD::TableCell &c)
{
    QString s1, s2;
    QTextStream stream1(&s1);
    stream1 << p;
    QTextStream stream2(&s2);
    stream2 << c;

    s1.replace(MD::s_newLineChar, MD::s_spaceChar);

    return s1 == s2;
}

bool operator!=(const MD::Item &i1,
                const MD::Item &i2)
{
    return !(i1 == i2);
}

bool operator!=(const MD::Paragraph &p,
                const MD::TableCell &c)
{
    return !(p == c);
}

} /* namespace MdEditor */
