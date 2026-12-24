/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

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
          QWidget *parent);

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

    //! Init.
    virtual void init();
    virtual int firstBaseline() const;
    virtual void updateWorkingDir(const QString &wd);
    bool hovered() const;

    bool hasHeightForWidth() const override;
    int heightForWidth(int w) const override;
    QSize sizeHint() const override;

protected:
    void enterEvent(QEnterEvent *e) override;
    void leaveEvent(QEvent *e) override;
    void paintEvent(QPaintEvent *) override;

protected:
    void initLayout();

private:
    Q_DISABLE_COPY(Block)

    QVector<Block *> m_children;
    QVBoxLayout *m_layout = nullptr;
    const Settings &m_settings;
    int m_cachedW = 0;
    int m_cachedH = 0;
    bool m_useHandle;
    bool m_hovered = false;
}; // class Block

} /* namespace MdEditor */
