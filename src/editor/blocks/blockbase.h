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
    BlockBase(QWidget *parent);

public:
    ~BlockBase() override;

    bool hasHeightForWidth() const override;
    int heightForWidth(int w) const override;
    QSize sizeHint() const override;

    virtual void updateFont(const QFont &font);

private:
    Q_DISABLE_COPY(BlockBase)
}; // class BlockBase

} /* namespace MdEditor */
