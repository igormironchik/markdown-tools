/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockquote.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// Blockquote
//

Blockquote::Blockquote(const Settings &s,
                       MD::Blockquote *b,
                       QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new QVBoxLayout,
                       true)
    , m_b(b)
{
}

Blockquote::~Blockquote() = default;

} /* namespace MdEditor */
