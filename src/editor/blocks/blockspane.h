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
class QThread;
QT_END_NAMESPACE

namespace MdEditor
{

class Editor;
class Find;

//
// BlocksPane
//

//! Pane with blocks.
class BlocksPane : public BlocksCollection
{
    Q_OBJECT

public:
    BlocksPane(const Settings &s,
               MainWindow *mainWindow,
               QStringListModel *tocModel,
               QWidget *parent);
    ~BlocksPane() override;

    //! \return Current file name.
    const QString &docName() const;
    //! \return Markdown content.
    QString markdownContent() const;

    void init() override;
    void updateFont(const QFont &f) override;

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
    QStackedWidget *m_stack = nullptr;
    QThread *m_workingThread = nullptr;
    QWidget *m_editorPane = nullptr;
    Editor *m_editor = nullptr;
    Find *m_find = nullptr;
    QSharedPointer<MD::Document> m_doc;
    QHash<MD::Item *, BlockBase *> m_hash;
    MD::Parser m_parser;
}; // class BlocksPane

} /* namespace MdEditor */
