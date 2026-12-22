/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

namespace MD
{

class Text;

}

namespace MdEditor
{

//
// Text
//

//! Text.
class Text : public InlineBlock
{
    Q_OBJECT

public:
    Text(const Settings &s,
         const QString &word,
         MD::Text *t,
         QWidget *parent,
         MD::Link *inLink,
         QThread *thread,
         const EditorStuff &editor);
    ~Text() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    void updateFont(const QFont &font) override;
    int baseline() const override;

protected:
    friend class BlocksCollector;

    void appendSpace();

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void calcGeometry();

private:
    Q_DISABLE_COPY(Text)

    MD::Text *m_t = nullptr;
    QString m_word;
    int m_width = -1;
    int m_height;
}; // class Text

} /* namespace MdEditor */
