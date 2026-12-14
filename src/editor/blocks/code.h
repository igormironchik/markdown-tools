/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/syntax.h>

namespace MD
{

class Code;

}

namespace MdEditor
{

//
// Code
//

//! Code.
class Code : public BlockBase
{
    Q_OBJECT

public:
    Code(const Settings &s,
         MD::Code *c,
         QWidget *parent);
    ~Code() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    void init() override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(Code)

    MD::Code *m_c = nullptr;
    QStringList m_lines;
    QSharedPointer<MdPdf::Syntax> m_codeSyntax;
    MdPdf::Syntax::Colors m_colored;
}; // class Code

} /* namespace MdEditor */
