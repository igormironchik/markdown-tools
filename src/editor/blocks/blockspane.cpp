/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "blockbase.h"

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(QWidget *parent)
    : BlocksCollection(parent)
{
}

BlocksPane::~BlocksPane() = default;

const QString &BlocksPane::docName() const
{
    return m_docName;
}

QString BlocksPane::markdownContent() const
{
    return QString();
}

void BlocksPane::load(const QString &path,
                      const QString &markdown,
                      const QString &wd)
{
}

void BlocksPane::stop()
{
    while (!children().isEmpty()) {
        takeBlockAt(0)->deleteLater();
    }
}

} /* namespace MdEditor */
