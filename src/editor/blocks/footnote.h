/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "listitem.h"

namespace MD
{

class Footnote;

}

namespace MdEditor
{

//
// Footnote
//

//! Footnote.
class Footnote : public ListItem
{
    Q_OBJECT

public:
    Footnote(const Settings &s,
             int number,
             int maxNumber,
             MD::Footnote *f,
             QThread *thread,
             const EditorStuff &editor,
             Block *parentBlock,
             QSharedPointer<MD::Document> doc,
             QWidget *parentWidget,
             BlocksPane *pane);
    ~Footnote() override;

    void init() override;
    int number() const;

    MD::Item *mdItem() const override;

private:
    void calcMarkerWidth();

private:
    Q_DISABLE_COPY(Footnote)

    MD::Footnote *m_f;
    int m_number = -1;
    int m_width = -1;
    int m_maxNumber = -1;
}; // class Footnote

} /* namespace MdEditor */
