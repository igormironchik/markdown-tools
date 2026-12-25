/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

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
class Code : public Block
{
    Q_OBJECT

public:
    Code(const Settings &s,
         MD::Code *c,
         QThread *thread,
         const EditorStuff &editor,
         Block *parentBlock,
         QSharedPointer<MD::Document> doc,
         QWidget *parentWidget,
         BlocksPane *pane);
    ~Code() override;

    void init() override;
    void updateFont(const QFont &) override;
    MD::Item *mdItem() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void calcGeometry();

private Q_SLOTS:
    void onUpdateLayout();

private:
    Q_DISABLE_COPY(Code)

    MD::Code *m_c = nullptr;
    QStringList m_lines;
    QSharedPointer<MdPdf::Syntax> m_codeSyntax;
    MdPdf::Syntax::Colors m_colored;
    QSize m_size;
}; // class Code

} /* namespace MdEditor */
