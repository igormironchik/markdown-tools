/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"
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
                  QWidget *parent,
                  MD::Link *inLink,
                  QThread *thread,
                  const EditorStuff &editor);
    ~InlineRawHtml() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    int heightForWidth(int) const override;

    void updateFont(const QFont &f) override;
    int baseline() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void calcGeometry();

private:
    Q_DISABLE_COPY(InlineRawHtml)

    MD::RawHtml *m_h = nullptr;
    int m_width = -1;
    int m_height = -1;
    QStringList m_lines;
}; // class InlineRawHtml

//
// RawHtml
//

//! Raw HTML.
class RawHtml : public BlocksCollection
{
    Q_OBJECT

public:
    RawHtml(const Settings &s,
            MD::RawHtml *h,
            QWidget *parent,
            QThread *thread,
            const EditorStuff &editor);
    ~RawHtml() override;

private:
    Q_DISABLE_COPY(RawHtml)

    InlineRawHtml *m_widget = nullptr;
}; // class RawHtml

} /* namespace MdEditor */
