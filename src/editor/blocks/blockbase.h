/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QWidget>

QT_BEGIN_NAMESPACE
class QThread;
QT_END_NAMESPACE

namespace MdEditor
{

class Settings;
class Editor;
class Find;

struct EditorStuff {
    QWidget *m_editorPane = nullptr;
    Editor *m_editor = nullptr;
    Find *m_find = nullptr;
};

//
// BlockBase
//

//! Base class for blocks.
class BlockBase : public QWidget
{
    Q_OBJECT

Q_SIGNALS:
    void firstBaselineChanged();

protected:
    BlockBase(const Settings &s,
              QWidget *parent,
              QThread *thread,
              const EditorStuff &editor);

public:
    ~BlockBase() override;

    bool hasHeightForWidth() const override;
    QSize sizeHint() const override;

    const Settings &settings() const;
    QThread *workingThread() const;

    virtual void init();
    virtual void updateFont(const QFont &font);
    virtual void updateWorkingDir(const QString &wd);
    virtual int firstBaseline() const;

    Editor *editor() const;
    Find *find() const;
    QWidget *editorPane() const;

private:
    Q_DISABLE_COPY(BlockBase)

    const Settings &m_settings;
    QThread *m_workingThread = nullptr;
    const EditorStuff &m_editor;
}; // class BlockBase

} /* namespace MdEditor */
