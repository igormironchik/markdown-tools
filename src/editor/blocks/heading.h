/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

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
class Heading : public BlocksCollection
{
    Q_OBJECT

public:
    Heading(const Settings &s,
            MD::Heading *h,
            QWidget *parent,
            QThread *thread,
            const EditorStuff &editor);
    ~Heading() override;

    void init() override;

protected:
    void updateFont(const QFont &f) override;

private:
    Q_DISABLE_COPY(Heading)

    MD::Heading *m_h = nullptr;
}; // class Heading

} /* namespace MdEditor */
