/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnote.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// Footnote
//

Footnote::Footnote(const Settings &s,
                   MD::Footnote *f,
                   QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new QVBoxLayout,
                       true)
    , m_f(f)
{
}

Footnote::~Footnote() = default;

} /* namespace MdEditor */
