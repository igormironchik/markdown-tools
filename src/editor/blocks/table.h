/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

QT_BEGIN_NAMESPACE
class QGridLayout;
QT_END_NAMESPACE

namespace MD
{

class Table;

}

namespace MdEditor
{

class TableCell;
class Overlay;

//
// Table
//

//! Table.
class Table : public Block
{
    Q_OBJECT

public:
    Table(const Settings &s,
          MD::Table *t,
          QThread *thread,
          bool useHandle,
          const EditorStuff &editor,
          Block *parentBlock,
          QSharedPointer<MD::Document> doc,
          QWidget *parentWidget,
          BlocksPane *pane);
    ~Table() override;

    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;

    MD::Item *mdItem() const override;

    void insertCell(TableCell *c,
                    int row,
                    int column);
    TableCell *cell(int row,
                    int column) const;

protected:
    bool insertEditorFor(QWidget *w) override;
    void insertEditorAt(int idx) override;
    void removeEditor() override;
    QString prepareEdits(QString md) override;
    void applyEdits(QHash<MD::Item *,
                          Block *> &hash,
                    QSharedPointer<MD::Document> collectFrom,
                    const QString &wd) override;

private:
    Q_DISABLE_COPY(Table)

    MD::Table *m_t = nullptr;
    QGridLayout *m_layout = nullptr;
    Overlay *m_overlay = nullptr;
    int m_editRow = -1;
    int m_editColumn = -1;
}; // class Table

} /* namespace MdEditor */
