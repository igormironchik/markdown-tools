/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockbase.h"

namespace MdEditor
{

//
// BlockBase
//

BlockBase::BlockBase(QWidget *parent)
    : QWidget(parent)
{
    QSizePolicy policy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    policy.setHeightForWidth(true);
    setSizePolicy(policy);
}

BlockBase::~BlockBase() = default;

QSize BlockBase::sizeHint() const
{
    return minimumSizeHint();
}

QSize BlockBase::minimumSizeHint() const
{
    static const int s_defaultWidth = 100;

    return QSize(s_defaultWidth, heightForWidth(s_defaultWidth));
}

} /* namespace MdEditor */
