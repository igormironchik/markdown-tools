/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "editor.h"
#include "toc.h"

QT_BEGIN_NAMESPACE
class QSplitter;
class QTreeWidget;
class QSortFilterProxyModel;
class QStackedWidget;
class QScrollArea;
QT_END_NAMESPACE

// Qt include.
#include <QDateTime>
#include <QFutureWatcher>

namespace MdEditor
{

class MainWindow;
class WebView;
class PreviewPage;
class HtmlDocument;
class WordWrapItemDelegate;
class FindWeb;
class GoToLine;
class TabWidget;
class WorkingDirectoryWidget;
class TocTreeView;
class TocModel;
class BlocksPane;
class BusyIndicator;

//
// StartupState
//

//! Startup state of the application.
struct StartupState {
    //! File name to open on startup.
    QString m_fileName;
    //! Working directory to set on startup.
    QString m_workingDir;
    //! Should all linked files be loaded on startup?
    bool m_loadAllLinked;
    //! Startup mode.
    QString m_mode;
}; // strucy StartupState

//
// Update
//

//! Information about update.
struct Update {
    QString m_url;
    QString m_tag;
    bool m_available = false;
}; // struct Update

//
// MainWindowPrivate
//

struct MainWindowPrivate {
    MainWindowPrivate(MainWindow *parent);
    //! Notify ToC tree to update their items' sizes.
    void notifyTocTree(QAbstractItemModel *model,
                       WordWrapItemDelegate *delegate,
                       const QModelIndex &parent);

    //! \return Separator for status bar.
    QFrame *makeSeparator() const;

    void initUi();

    void handleCurrentTab();

    //! \return Data for ToC item.
    StringDataVec paragraphToMenuText(MD::Paragraph *p,
                                      bool skipRtl = false);

    //! Populate ToC tree view.
    void initMarkdownMenu(bool necessarily = false);

    //! Run function when editor will be ready.
    template<class Func>
    void runWhenEditorReady(Func f)
    {
        if (m_editor->isReady()) {
            f();
        } else {
            m_funcsQueue.push_back(std::move(f));
        }
    }

    //! Show status message.
    void showStatusMessage(const QString &msg);

    MainWindow *m_q = nullptr;
    Editor *m_editor = nullptr;
    WebView *m_preview = nullptr;
    PreviewPage *m_page = nullptr;
    QStackedWidget *m_stack = nullptr;
    QScrollArea *m_scroll = nullptr;
    BlocksPane *m_pane = nullptr;
    QSplitter *m_tabEditorSplitter = nullptr;
    QSplitter *m_editorPreviewSplitter = nullptr;
    QWidget *m_sidebarPanel = nullptr;
    HtmlDocument *m_html = nullptr;
    WordWrapItemDelegate *m_delegate = nullptr;
    Find *m_find = nullptr;
    FindWeb *m_findWeb = nullptr;
    GoToLine *m_gotoline = nullptr;
    TabWidget *m_tabs = nullptr;
    QAction *m_newAction = nullptr;
    QAction *m_openAction = nullptr;
    QAction *m_saveAction = nullptr;
    QAction *m_saveAsAction = nullptr;
    QAction *m_toggleFindAction = nullptr;
    QAction *m_toggleFindWebAction = nullptr;
    QAction *m_toggleGoToLineAction = nullptr;
    QAction *m_editMenuAction = nullptr;
    QAction *m_editBlocksMenuAction = nullptr;
    QAction *m_loadAllSeparatorAction = nullptr;
    QAction *m_loadAllAction = nullptr;
    QAction *m_viewAction = nullptr;
    QAction *m_livePreviewAction = nullptr;
    QAction *m_convertToPdfAction = nullptr;
    QAction *m_addTOCAction = nullptr;
    QAction *m_nextMisspelled = nullptr;
    QAction *m_tabAction = nullptr;
    QAction *m_backtabAction = nullptr;
    QAction *m_goBackAction = nullptr;
    QAction *m_goFwdAction = nullptr;
    QAction *m_orientAction = nullptr;
    QAction *m_modeSeparator = nullptr;
    QAction *m_modeAction = nullptr;
    QAction *m_mdStandardAction = nullptr;
    QAction *m_refreshAction = nullptr;
    QAction *m_toggleLineNumbersAction = nullptr;
    QAction *m_toggleUnprintableCharacters = nullptr;
    QAction *m_settingsSeparator = nullptr;
#if defined(Q_OS_WIN) && defined(MD_BREEZE)
    QAction *m_themeAction = nullptr;
#endif
    QMenu *m_actionMenu = nullptr;
    QMenu *m_standardEditMenu = nullptr;
    QMenu *m_settingsMenu = nullptr;
    QMenu *m_formatMenu = nullptr;
    QToolButton *m_backBtn = nullptr;
    QToolButton *m_fwdBtn = nullptr;
    QWidget *m_filePanel = nullptr;
    QTreeWidget *m_fileTree = nullptr;
    QWidget *m_tocPanel = nullptr;
    QWidget *m_editorPreviewWidget = nullptr;
    QWidget *m_editorPanel = nullptr;
    QWidget *m_previewPanel = nullptr;
    QFrame *m_pinSeparator = nullptr;
    QFrame *m_labelSeparator = nullptr;
    BusyIndicator *m_busy = nullptr;
    WorkingDirectoryWidget *m_workingDirectoryWidget = nullptr;
    TocTreeView *m_tocTree = nullptr;
    TocModel *m_tocModel = nullptr;
    QStringListModel *m_urlAutoCompleteModel = nullptr;
    QSortFilterProxyModel *m_filterTocModel = nullptr;
    QLabel *m_cursorPosLabel = nullptr;
    QLineEdit *m_tocFilterLine = nullptr;
    QToolButton *m_pinPreviewEditor = nullptr;
    bool m_sizesInitialized = false;
    bool m_shownAlready = false;
    bool m_loadAllFlag = false;
    bool m_previewMode = false;
    bool m_tabsVisible = false;
    bool m_livePreviewVisible = true;
    QSharedPointer<MD::Document> m_mdDoc;
    QSharedPointer<MD::Document> m_tocDoc;
    QString m_baseUrl;
    QString m_rootFilePath;
    QString m_mdPdfExe;
    QString m_htmlContent;
    QString m_tmpWorkingDir;
    QString m_requestedRef;
    int m_tabWidth = -1;
    int m_minTabWidth = -1;
    int m_currentTab = 0;
    int m_settingsWindowWidth = -1;
    int m_settingsWindowHeight = -1;
    bool m_settingsWindowMaximized = false;
    bool m_isDefaultFile = true;
    bool m_horizontalOrient = true;
    QVector<std::function<void()>> m_funcsQueue;
    QStringList m_navigationStack;
    int m_navigationStackIdx = -1;
    StartupState m_startupState;
    //! Names of files available in navigation toolbar.
    QSet<QString> m_fullFileNames;
    QDateTime m_lastCheckForUpdates;
    QString m_updatesAbailable;
    QString m_updatesUrl;
    QFutureWatcher<Update> *m_updateWatcher = nullptr;
}; // struct MainWindowPrivate

} /* namespace MdEditor */
