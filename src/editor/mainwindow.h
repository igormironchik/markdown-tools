/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "html.h"
#include "mainwindow_p.h"

// Qt include.
#include <QFile>
#include <QMainWindow>
#include <QScopedPointer>
#include <QSharedPointer>
#include <QTextBlock>

QT_BEGIN_NAMESPACE
class QTreeWidgetItem;
QT_END_NAMESPACE

//! Namespace for Markdown editor.
namespace MdEditor
{

static const QString s_editingMode = QStringLiteral("editor");
static const QString s_previewMode = QStringLiteral("preview");
static const QString s_blocksMode = QStringLiteral("blocks");

//
// MainWindow
//

//! Main window.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow() override;

    //! Try to navigate to file.
    bool tryToNavigate(const QString &fileName);

public Q_SLOTS:
    //! Open file.
    void openFile(const QString &path);
    //! Reorganize UI to show only Web preview.
    void openInPreviewMode();
    //! Load all linked files.
    void loadAllLinkedFiles();
    //! Set working directory.
    void setWorkingDirectory(const QString &path);
    //! Set startup state.
    void setStartupState(const MdEditor::StartupState &st);
    //! Show the extract from Markdown Standard for the cursor.
    void showMarkdownStandard(QTextCursor c);
    //! Read configuration.
    void readCfg();

protected:
    void resizeEvent(QResizeEvent *e) override;
    void closeEvent(QCloseEvent *e) override;
    bool event(QEvent *event) override;

private Q_SLOTS:
    void onFileNew();
    void onFileOpen();
    void onFileSave();
    void onFileSaveAs();
    void onTextChanged();
    void onAbout();
    void onAboutQt();
    void onLineHovered(int lineNumber,
                       const QPoint &pos);
    void onLineNumberContextMenuRequested(int lineNumber,
                                          const QPoint &pos);
    void onFind(bool on);
    void onFindWeb(bool on);
    void onGoToLine(bool on);
    void onMisspelledFount(bool found);
    void onNextMisspelled();
    void onChooseFont();
    void onLessFontSize();
    void onMoreFontSize();
    void onToolHide();
    void onCursorPositionChanged();
    void onEditMenuActionTriggered(QAction *action);
    void onNavigationDoubleClicked(QTreeWidgetItem *item,
                                   int column);
    void onTogglePreviewAction(bool checked);
    void onChangeOrient();
    void onToggleLivePreviewAction(bool checked);
    void onShowLicenses();
    void onConvertToPdf();
    void onAddTOC();
    void onChangeColors();
    void onTocClicked(const QModelIndex &index);
    void onTabClicked(int index);
    void onSettings();
    void onTabActivated();
    void onWorkingDirectoryChange(const QString &);
    void onScrollWebViewTo(const QString &id);
    void onEditorReady();
    void onSetWorkingDirectory();
    void onProcessQueue();
    void onFirstTimeShown();
    void onGoBack();
    void onGoForward();
    void onOpenRequestedRef();
    void onScrollEditor(const QString &id);
    void onOpenFileInEditor(const QString &anchor,
                            const QString &id);
    void scrollPreview(const QString &id,
                       qsizetype count,
                       bool code,
                       qsizetype fromTop);
    void onEditorScrolled(int);
    void scrollToCursor();
    void onPinPreviewEditor(bool checked);
    void onMarkdownStandardHelp();
    void onCheckForUpdates();
    void onCheckForUpdatesFinished();
    void onAddUpdatesButton();
    void onRefresh();
#if defined(Q_OS_WIN) && defined(MD_BREEZE)
    void onChangeTheme();
#endif
    void onMermaidReady(QHash<QString,
                              QString> svg);
    void onModeChange();

private:
    template<class Func>
    void scrollPreview(int lineNumber,
                       Func func,
                       const QPoint &pos)
    {
        const auto items = m_d->m_editor->syntaxHighlighter().findFirstInCache(
            {0, lineNumber, m_d->m_editor->document()->findBlockByLineNumber(lineNumber).length(), lineNumber});

        if (!items.isEmpty()) {
            const auto it = m_d->m_editor->idsMap().find(items.front());

            if (it != m_d->m_editor->idsMap().cend()) {
                qsizetype count = 0;
                qsizetype fromTop = -1;
                bool code = false;

                if (items.back()->type() == MD::ItemType::Code && !static_cast<MD::Code *>(items.back())->isInline()) {
                    auto c = static_cast<MD::Code *>(items.back());
                    const auto hash = QCryptographicHash::hash(c->text().toUtf8(), QCryptographicHash::Sha256);

                    if (!(MdPdf::mermaidSyntax().contains(c->syntax().toLower().trimmed())
                          && HtmlConv::mmdSvg().contains(hash))) {
                        count = lineNumber - items.back()->startLine();
                        fromTop = items.back()->startLine() - items.front()->startLine();
                        code = true;
                    }
                } else {
                    count = lineNumber - items.front()->startLine();
                }

                func(it.value(), count, code, pos, fromTop);
            }
        }
    }

    //! Update style setting of the application.
    void updateStyle(bool updateHtml,
                     bool switchToDefaultColors,
                     bool doApplyTheme);

    //! \return Is editor in text editing mode?
    bool isTextEditingMode() const;
    //! Enable/disable actions not needed in blocks mode.
    void enableTextEditingActions(bool on);
    //! Enable/disable actions not needed in preview mode.
    void enablePreviewActions(bool on);

private:
    //! \return Is document was changed?
    bool isModified() const;
    //! \return HTML content.
    const QString &htmlContent() const;
    //! Save configuration.
    void saveCfg() const;
    //! Read all linked files.
    void readAllLinked(bool updateRootFileName = false);
    //! Update window title.
    void updateWindowTitle();
    //! Update "Load All Linked Files" action's text.
    void updateLoadAllLinkedFilesMenuText();
    //! Switch to alone file mode.
    void closeAllLinkedFiles();
    //! Show/hide left tabbed sidebar.
    void showOrHideTabs();
    //! Real implementation of loading all linked files.
    void loadAllLinkedFilesImpl();
    //! Open a file from navigation toolbar.
    void openFileFromNavigationToolbar(const QString &path,
                                       bool modifyStack = true);
    //! Ask about unsaved file.
    bool askAboutUnsavedFile();
    //! Get file.
    QPair<QSharedPointer<QFile>,
          bool>
    getFile(const QString &path);
    //! Set state of the editor/preview splitter.
    void setStateOfEditorPreviewSplitter(bool updateHtml);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

protected:
    friend class BlocksPane;

    QAction *refreshAction() const;
    MainWindowPrivate *pimpl() const;

private:
    Q_DISABLE_COPY(MainWindow)

    friend struct MainWindowPrivate;
    friend class Find;
    friend class FindWeb;
    friend class GoToLine;
    friend class Editor;

    QScopedPointer<MainWindowPrivate> m_d;
}; // class MainWindow

} /* namespace MdEditor */
