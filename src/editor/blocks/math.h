/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

namespace MD
{

class Math;

}

namespace MdEditor
{

//
// Math
//

//! Math.
class Math : public InlineBlock
{
    Q_OBJECT

public:
    Math(const Settings &s,
         MD::Math *m,
         QWidget *parent,
         MD::Link *inLink,
         QThread *thread,
         const EditorStuff &editor);
    ~Math() override;

    bool isInline() const;

    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;
    int heightForWidth(int) const override;

    int baseline() const override;
    void updateFont(const QFont &f) override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void initPixmap();

private:
    Q_DISABLE_COPY(Math)

    QPixmap m_expr;
    MD::Math *m_m = nullptr;
    int m_baseline = 0;
}; // class Math

} /* namespace MdEditor */
