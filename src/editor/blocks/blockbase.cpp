/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockbase.h"

// Qt include.
#include <QApplication>
#include <QMouseEvent>
#include <QEnterEvent>
#include <QPainter>
#include <QPalette>

namespace MdEditor
{

//
// BlockBase
//

BlockBase::BlockBase(QWidget *parent, bool enableHandle)
    : QWidget(parent)
    , m_enableHandle(enableHandle)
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

static const int s_handleWidth = 15;
static const int s_handleHeight = 25;
static const int s_margin = 3;

int BlockBase::heightForWidth(int) const
{
    return s_handleHeight + 2 * s_margin;
}

void BlockBase::drawHandle(QPainter *p)
{
    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    p->setPen(Qt::NoPen);
    p->setBrush(qApp->palette().color(QPalette::Window));
    p->drawRoundedRect(handleRect(), s_margin, s_margin);
    p->restore();
}

QRect BlockBase::handleRect() const
{
    return QRect(s_margin, s_margin, s_handleWidth, s_handleHeight);
}

void BlockBase::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setPen(Qt::NoPen);
    p.setBrush(palette().color(QPalette::Base));
    p.drawRect(rect());

    if (m_drawHandle) {
        drawHandle(&p);
    }
}

void BlockBase::mousePressEvent(QMouseEvent *e)
{

}

void BlockBase::mouseMoveEvent(QMouseEvent *e)
{

}

void BlockBase::mouseReleaseEvent(QMouseEvent *e)
{

}

void BlockBase::enterEvent(QEnterEvent *e)
{
    if (m_enableHandle) {
        m_drawHandle = true;

        update();
    }

    e->accept();
}

void BlockBase::leaveEvent(QEvent *e)
{
    if (m_enableHandle) {
        m_drawHandle = false;

        update();
    }

    e->accept();
}

} /* namespace MdEditor */
