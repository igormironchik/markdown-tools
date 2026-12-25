/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "paragraph.h"

namespace MD
{

class Heading;

}

namespace MdEditor
{

//
// Heading
//

//! Heading.
class Heading : public Paragraph
{
    Q_OBJECT

public:
    Heading(const Settings &s,
            MD::Heading *h,
            QThread *thread,
            const EditorStuff &editor,
            Block *parentBlock,
            QSharedPointer<MD::Document> doc,
            QWidget *parentWidget,
            BlocksPane *pane);
    ~Heading() override;

    void init() override;
    MD::Item *mdItem() const override;

protected:
    void updateFont(const QFont &f) override;

private:
    Q_DISABLE_COPY(Heading)

    MD::Heading *m_h = nullptr;
}; // class Heading

} /* namespace MdEditor */
