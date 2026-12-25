/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "heading.h"
#include "../settings.h"
#include "paragraphlayout.h"

// md4qt include.
#include <md4qt/src/doc.h>

namespace MdEditor
{

//
// Heading
//

Heading::Heading(const Settings &s,
                 MD::Heading *h,
                 QThread *thread,
                 const EditorStuff &editor,
                 Block *parentBlock,
                 QSharedPointer<MD::Document> doc,
                 QWidget *parentWidget,
                 BlocksPane *pane)
    : Paragraph(s,
                h->text().get(),
                thread,
                true,
                editor,
                parentBlock,
                doc,
                parentWidget,
                pane)
    , m_h(h)
{
}

Heading::~Heading() = default;

void Heading::init()
{
    Block::init();

    updateFont(settings().m_blockFont);
}

MD::Item *Heading::mdItem() const
{
    return m_h;
}

void Heading::updateFont(const QFont &f)
{
    auto tmp = f;
    tmp.setBold(true);

    int size = f.pointSize() > 0 ? f.pointSize() : f.pixelSize();

    size += (qreal)(7 - m_h->level()) * ((qreal)(size) * 0.15);

    if (f.pointSize() > 0) {
        tmp.setPointSize(size);
    } else {
        tmp.setPixelSize(size);
    }

    Paragraph::updateFont(tmp);
}

} /* namespace MdEditor */
