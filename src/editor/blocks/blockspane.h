/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MdEditor
{

//
// BlocksPane
//

//! Pane with blocks.
class BlocksPane : public BlocksCollection
{
    Q_OBJECT

public:
    explicit BlocksPane(QWidget *parent);
    ~BlocksPane() override;

    //! \return Current file name.
    const QString &docName() const;
    //! \return Markdown content.
    QString markdownContent() const;

public Q_SLOTS:
    //! Load the document.
    void load(const QString &path,
              const QString &markdown,
              const QString &wd);
    //! Clear pane.
    void stop();

private:
    Q_DISABLE_COPY(BlocksPane)

    QString m_docName;
}; // class BlocksPane

} /* namespace MdEditor */
