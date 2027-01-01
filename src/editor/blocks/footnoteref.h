/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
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

class Block;

//
// FootnoteRef
//

//! FootnoteRef.
class FootnoteRef : public InlineBlock
{
public:
    FootnoteRef(const Settings &s,
                const QHash<MD::Item *,
                            Block *> &hash,
                QSharedPointer<MD::Document> doc,
                MD::FootnoteRef *t,
                MD::Link *inLink,
                QThread *thread,
                QWidget *parent);
    ~FootnoteRef() override;

    int baseline() const override;
    void updateFont(const QFont &f) override;
    QSize size() const override;
    void draw(QPainter &p,
              bool highlightLink) override;
    bool isPartOfLink(MD::Item *l) const override;
    MD::Item *link() const override;

private:
    void calcGeometry();
    QFont actualFont() const;

private:
    QSize m_size;
    MD::FootnoteRef *m_t = nullptr;
    int m_baseline = -1;
    const QHash<MD::Item *, Block *> &m_hash;
    QSharedPointer<MD::Document> m_doc;
}; // class FootnoteRef

} /* namespace MdEditor */
