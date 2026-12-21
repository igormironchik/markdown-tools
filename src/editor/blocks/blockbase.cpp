/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockbase.h"
#include "../settings.h"

// Qt include.
#include <QLayout>

namespace MdEditor
{

//
// BlockBase
//

BlockBase::BlockBase(const Settings &s,
                     QWidget *parent,
                     QThread *thread)
    : QWidget(parent)
    , m_settings(s)
    , m_workingThread(thread)
{
    QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);
}

BlockBase::~BlockBase() = default;

void BlockBase::init()
{
    updateFont(settings().m_blockFont);
}

bool BlockBase::hasHeightForWidth() const
{
    return true;
}

int BlockBase::heightForWidth(int w) const
{
    if (layout()) {
        return layout()->hasHeightForWidth() ? layout()->heightForWidth(w) : layout()->sizeHint().height();
    }

    return QWidget::heightForWidth(w);
}

QSize BlockBase::sizeHint() const
{
    if (layout()) {
        if (layout()->hasHeightForWidth()) {
            const int w = width() > 0 ? width() : layout()->sizeHint().width();
            return QSize(w, heightForWidth(w));
        }
        return layout()->sizeHint();
    }
    return QWidget::sizeHint();
}

void BlockBase::updateFont(const QFont &font)
{
    setFont(font);

    updateGeometry();
}

int BlockBase::firstBaseline() const
{
    return -1;
}

const Settings &BlockBase::settings() const
{
    return m_settings;
}

QThread *BlockBase::workingThread() const
{
    return m_workingThread;
}

} /* namespace MdEditor */
