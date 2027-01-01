/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"
#include "link.h"

namespace MD
{

class RawHtml;

}

namespace MdEditor
{

//
// InlineRawHtml
//

//! Inline raw HTML.
class InlineRawHtml : public InlineBlock
{
public:
    InlineRawHtml(const Settings &s,
                  MD::RawHtml *h,
                  MD::Link *inLink,
                  QThread *thread,
                  QWidget *parent);
    ~InlineRawHtml() override;

    QSize size() const override;
    void updateFont(const QFont &f) override;
    int baseline() const override;
    void draw(QPainter &p,
              bool highlightLink) override;
    MD::Item *mdItem() const;

private:
    void calcGeometry();

private:
    MD::RawHtml *m_h = nullptr;
    QStringList m_lines;
    QSize m_size;
}; // class InlineRawHtml

//
// RawHtml
//

//! Raw HTML.
class RawHtml : public Block
{
    Q_OBJECT

public:
    RawHtml(const Settings &s,
            MD::RawHtml *h,
            QThread *thread,
            const EditorStuff &editor,
            Block *parentBlock,
            QSharedPointer<MD::Document> doc,
            QWidget *parentWidget,
            BlocksPane *pane);
    ~RawHtml() override;

    QSize minimumSizeHint() const override;
    void updateFont(const QFont &f) override;
    MD::Item *mdItem() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    Q_DISABLE_COPY(RawHtml)

    InlineRawHtml m_widget;
}; // class RawHtml

} /* namespace MdEditor */
