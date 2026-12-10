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
    explicit BlockBase(QWidget *parent);

public:
    ~BlockBase() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

private:
    Q_DISABLE_COPY(BlockBase)
}; // class BlockBase

} /* namespace MdEditor */
