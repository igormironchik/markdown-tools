/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md4qt include.
#include <md4qt/src/doc.h>

// Qt include.
#include <QWidget>

QT_BEGIN_NAMESPACE
class QVBoxLayout;
QT_END_NAMESPACE

namespace MdEditor
{

static const int s_handleWidth = 12;
static const int s_handleHeight = 5;

class Settings;
class Editor;
class Find;

struct EditorStuff {
    QWidget *m_editorPane = nullptr;
    Editor *m_editor = nullptr;
    Find *m_find = nullptr;
};

//
// Block
//

//! Interface for collection of blocks.
class Block : public QWidget
{
    Q_OBJECT

Q_SIGNALS:
    void firstBaselineChanged();
    void updateLayout();

protected:
    Block(const Settings &s,
          bool useHandle,
          QThread *thread,
          const EditorStuff &editor,
          Block *parentBlock,
          QSharedPointer<MD::Document> doc,
          QWidget *parentWidget);

public:
    ~Block() override;

    //! Append child block.
    virtual void appendBlock(Block *child);
    //! Insert the block at the given position.
    virtual void insertBlockAt(qsizetype idx,
                               Block *child);
    //! Take the block at the give position.
    //! Caller takes ownership of the returned block.
    virtual Block *takeBlockAt(qsizetype idx);
    //! \return Index of the block.
    virtual qsizetype blockIndex(Block *child);
    //! \return Children.
    virtual QVector<Block *> &childrenBlocks();
    //! \return Children.
    virtual const QVector<Block *> &childrenBlocks() const;
    //! Update font.
    virtual void updateFont(const QFont &f);
    //! \return Settings.
    const Settings &settings() const;
    //! \return Layout.
    QVBoxLayout *childrenLayout() const;
    //! \return Parent block.
    Block *parentBlock() const;
    //! \return Document.
    QSharedPointer<MD::Document> document() const;
    //! Set document.
    void setDocument(QSharedPointer<MD::Document> doc);
    //! \return Editor stuff.
    const EditorStuff &editor() const;
    //! \return Working thread.
    QThread *workingThread() const;
    //! \return Markdown item.
    virtual MD::Item *mdItem() const;

    //! Init.
    virtual void init();
    virtual int firstBaseline() const;
    virtual void updateWorkingDir(const QString &wd);
    bool hovered() const;

    bool hasHeightForWidth() const override;
    int heightForWidth(int w) const override;
    QSize sizeHint() const override;

public Q_SLOTS:
    void showEditor();

protected:
    void enterEvent(QEnterEvent *e) override;
    void leaveEvent(QEvent *e) override;
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

protected:
    void initLayout();

private:
    void insertEditorAt(int idx, const QString &md);

private:
    Q_DISABLE_COPY(Block)

    QVector<Block *> m_children;
    QVBoxLayout *m_layout = nullptr;
    const Settings &m_settings;
    Block *m_parent = nullptr;
    QThread *m_thread = nullptr;
    const EditorStuff &m_editor;
    QSharedPointer<MD::Document> m_doc;
    int m_cachedW = 0;
    int m_cachedH = 0;
    bool m_useHandle;
    bool m_hovered = false;
    bool m_pressed = false;
}; // class Block

} /* namespace MdEditor */
