/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

namespace MdEditor
{

//
// FootnotesLine
//

//! Footnotes line
class FootnotesLine : public Block
{
    Q_OBJECT

public:
    FootnotesLine(const Settings &s,
                  QThread *thread,
                  bool useHandle,
                  const EditorStuff &editor,
                  Block *parentBlock,
                  QSharedPointer<MD::Document> doc,
                  QWidget *parentWidget,
                  BlocksPane *pane);
    ~FootnotesLine() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(FootnotesLine)
}; // class FootnotesLine

} /* namespace MdEditor */
