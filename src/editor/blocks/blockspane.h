/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "../settings.h"
#include "block.h"

QT_BEGIN_NAMESPACE
class QScrollArea;
class QUndoStack;
QT_END_NAMESPACE

namespace MdEditor
{

class Editor;
class Find;

//
// BlocksPane
//

//! Pane with blocks.
class BlocksPane : public Block
{
    Q_OBJECT

public:
    BlocksPane(const Settings &s,
               MainWindow *mainWindow,
               QStringListModel *tocModel,
               QScrollArea *parent);
    ~BlocksPane() override;

    //! \return Current file name.
    const QString &docName() const;
    //! \return Markdown content.
    QString markdownContent() const;

    void init() override;
    void updateFont(const QFont &f) override;

    Find *find() const;
    Editor *editor() const;

    qsizetype footnotesCount() const;
    void appendFootnote(Block *child);
    Block *firstFootnote() const;

    qsizetype linkRefsCount() const;
    void appendLinkRef(Block *child);

    MainWindow *mainWindow() const;
    QUndoStack *undoStack() const;

public Q_SLOTS:
    //! Load the document.
    void load(const QString &fileName,
              const QString &markdown,
              const QString &wd);
    //! Clear pane.
    void stop();
    //! Hide editor.
    void hideEditor();
    //! Show editor.
    void showEditorFor(Block *block);
    void onEditMenuActionTriggered(QAction *action);
    void initEditMenu();
    void deinitEditMenu();
    void scrollTo(const QString &label);
    void openUrl(const QString &url);
    void undo();
    void redo();

private:
    Q_DISABLE_COPY(BlocksPane)

    QString m_docName;
    QAction *m_undoAction = nullptr;
    QAction *m_redoAction = nullptr;
    QThread *m_workingThread = nullptr;
    QAction *m_blocksEditMenuAction = nullptr;
    QMenu *m_standardEditMenu = nullptr;
    MainWindow *m_mainWindow = nullptr;
    Block *m_lastFootnote = nullptr;
    Block *m_firstFootnote = nullptr;
    Block *m_lastLinkRef = nullptr;
    QScrollArea *m_scroll = nullptr;
    QUndoStack *m_undo = nullptr;
    EditorStuff m_editor;
    QHash<MD::Item *, Block *> m_hash;
    MD::Parser m_parser;
    qsizetype m_footnotesCount = 0;
    qsizetype m_linkRefsCount = 0;
}; // class BlocksPane

} /* namespace MdEditor */
