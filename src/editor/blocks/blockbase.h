/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QWidget>

namespace MdEditor
{

//
// BlockBase
//

//! Base class for blocks.
class BlockBase : public QWidget
{
    Q_OBJECT

protected:
    BlockBase(QWidget *parent, bool enableHandle = true);

public:
    ~BlockBase() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    int heightForWidth(int w) const override;

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void enterEvent(QEnterEvent *e) override;
    void leaveEvent(QEvent *e) override;

private:
    void drawHandle(QPainter *p);
    QRect handleRect() const;

private:
    Q_DISABLE_COPY(BlockBase)

    bool m_enableHandle = true;
    bool m_drawHandle = false;
}; // class BlockBase

} /* namespace MdEditor */
