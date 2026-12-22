/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

// md4qt include.
#include <md4qt/src/doc.h>

namespace MD
{

class FootnoteRef;

}

namespace MdEditor
{

//
// FootnoteRef
//

//! FootnoteRef.
class FootnoteRef : public InlineBlock
{
    Q_OBJECT

public:
    FootnoteRef(const Settings &s,
                const QHash<MD::Item *,
                            BlockBase *> &hash,
                QSharedPointer<MD::Document> doc,
                MD::FootnoteRef *t,
                QWidget *parent,
                MD::Link *inLink,
                QThread *thread,
                const EditorStuff &editor);
    ~FootnoteRef() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    int baseline() const override;
    void updateFont(const QFont &f) override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void calcGeometry();
    QFont actualFont() const;

private:
    Q_DISABLE_COPY(FootnoteRef)

    MD::FootnoteRef *m_t = nullptr;
    int m_width = -1;
    int m_height = -1;
    int m_baseline = -1;
    const QHash<MD::Item *, BlockBase *> &m_hash;
    QSharedPointer<MD::Document> m_doc;
}; // class FootnoteRef

} /* namespace MdEditor */
