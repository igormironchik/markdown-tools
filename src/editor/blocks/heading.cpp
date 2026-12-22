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
                 QWidget *parent,
                 QThread *thread,
                 const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       new ParagraphLayout,
                       true,
                       thread,
                       editor)
    , m_h(h)
{
}

Heading::~Heading() = default;

void Heading::init()
{
    BlocksCollection::init();

    updateFont(settings().m_blockFont);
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

    for (auto i = 0; i < childrenBlocks().size(); ++i) {
        childrenBlocks()[i]->updateFont(tmp);
    }
}

} /* namespace MdEditor */
