/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockbase.h"

// Qt include.
#include <QLayout>

namespace MdEditor
{

//
// BlockBase
//

BlockBase::BlockBase(QWidget *parent)
    : QWidget(parent)
{
    QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);
}

BlockBase::~BlockBase() = default;

bool BlockBase::hasHeightForWidth() const
{
    return layout() ? layout()->hasHeightForWidth() : QWidget::hasHeightForWidth();
}

int BlockBase::heightForWidth(int w) const
{
    return layout() ? layout()->heightForWidth(w) : QWidget::heightForWidth(w);
}

QSize BlockBase::sizeHint() const
{
    if (layout()) {
        const int w = width() > 0 ? width() : layout()->sizeHint().width();
        return QSize(w, heightForWidth(w));
    }
    return QWidget::sizeHint();
}

void BlockBase::updateFont(const QFont &font)
{
    setFont(font);

    updateGeometry();
}

} /* namespace MdEditor */
