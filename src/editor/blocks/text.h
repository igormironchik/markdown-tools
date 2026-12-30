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
public:
    Text(const Settings &s,
         const QString &word,
         MD::Text *t,
         MD::Link *inLink,
         QThread *thread,
         QWidget *parent);
    ~Text() override;

    QSize size() const override;
    void updateFont(const QFont &font) override;
    int baseline() const override;
    void draw(QPainter &p,
              bool highlightLink) override;

protected:
    friend class BlocksCollector;

    void appendSpace();

private:
    void calcGeometry();

private:
    MD::Text *m_t = nullptr;
    QString m_word;
    QSize m_size;
}; // class Text

} /* namespace MdEditor */
