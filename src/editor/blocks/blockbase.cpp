/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockbase.h"
#include "../settings.h"

// Qt include.
#include <QLayout>

namespace MdEditor
{

//
// BlockBase
//

BlockBase::BlockBase(const Settings &s,
                     QWidget *parent,
                     QThread *thread,
                     const EditorStuff &editor)
    : QWidget(parent)
    , m_settings(s)
    , m_workingThread(thread)
    , m_editor(editor)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

BlockBase::~BlockBase() = default;

void BlockBase::init()
{
    updateFont(settings().m_blockFont);
}

bool BlockBase::hasHeightForWidth() const
{
    return true;
}

QSize BlockBase::sizeHint() const
{
    if (layout()) {
        if (layout()->hasHeightForWidth()) {
            const int w = width() > 0 ? width() : layout()->sizeHint().width();
            return QSize(w, heightForWidth(w));
        }
        return layout()->sizeHint();
    }
    return QWidget::sizeHint();
}

void BlockBase::updateFont(const QFont &font)
{
    setFont(font);

    updateGeometry();
}

void BlockBase::updateWorkingDir(const QString &)
{
}

int BlockBase::firstBaseline() const
{
    return -1;
}

const Settings &BlockBase::settings() const
{
    return m_settings;
}

QThread *BlockBase::workingThread() const
{
    return m_workingThread;
}

Editor *BlockBase::editor() const
{
    return m_editor.m_editor;
}

Find *BlockBase::find() const
{
    return m_editor.m_find;
}

QWidget *BlockBase::editorPane() const
{
    return m_editor.m_editorPane;
}

} /* namespace MdEditor */
