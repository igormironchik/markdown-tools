/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "../settings.h"
#include "blockscollection.h"

QT_BEGIN_NAMESPACE
class QStackedWidget;
QT_END_NAMESPACE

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

    //! Set settings.
    void setSettings(const Settings &s);

public Q_SLOTS:
    //! Load the document.
    void load(const QString &fileName,
              const QString &markdown,
              const QString &wd);
    //! Clear pane.
    void stop();

private:
    Q_DISABLE_COPY(BlocksPane)

    QString m_docName;
    const Settings *m_settings = nullptr;
    QStackedWidget *m_stack = nullptr;
    QSharedPointer<MD::Document> m_doc;
    MD::Parser m_parser;
}; // class BlocksPane

} /* namespace MdEditor */
