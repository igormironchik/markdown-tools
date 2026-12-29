/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

namespace MD
{

class Link;

}

namespace MdEditor
{

//
// LinkRef
//

//! Link reference.
class LinkRef : public Block
{
    Q_OBJECT

public:
    LinkRef(const QString &wd,
            const Settings &s,
            MD::Link *l,
            QThread *thread,
            const EditorStuff &editor,
            Block *parentBlock,
            QSharedPointer<MD::Document> doc,
            QWidget *parentWidget,
            BlocksPane *pane);
    ~LinkRef() override;

    QSize minimumSizeHint() const override;
    MD::Item *mdItem() const override;
    void updateFont(const QFont &) override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(LinkRef)

    MD::Link *m_l = nullptr;
    QString m_text;
}; // class LinkRef

} /* namespace MdEditor */
