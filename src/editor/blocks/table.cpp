/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "table.h"
#include "../mainwindow.h"
#include "../settings.h"
#include "blockscollector.h"
#include "blockspane.h"
#include "const.h"
#include "md.h"
#include "tablecell.h"
#include "undoeditcell.h"

// md4qt include.
#include <md4qt/src/constants.h>

// Qt include.
#include <QGridLayout>
#include <QPainter>

namespace MdEditor
{

class Overlay : public QWidget
{
public:
    Overlay(const Settings &s,
            QWidget *parent)
        : QWidget(parent)
        , m_layout(new QVBoxLayout(this))
        , m_s(s)
    {
        m_layout->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
    }

    ~Overlay() override = default;

    void setEdges(bool right,
                  bool bottom)
    {
        m_right = right;
        m_bottom = bottom;
    }

    void setWidget(QWidget *w)
    {
        m_layout->addWidget(w);
    }

    void clearWidget(QWidget *w)
    {
        m_layout->removeWidget(w);
        w->setParent(nullptr);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);

        if (m_s.m_colors.m_enabled) {
            p.setPen(m_s.m_colors.m_tableColor);
        } else {
            p.setPen(palette().color(QPalette::Text));
        }

        p.setBrush(palette().color(QPalette::Base));

        p.drawRect(rect().adjusted(0, 0, m_right ? -1 : 0, m_bottom ? -1 : 0));
    }

private:
    QVBoxLayout *m_layout = nullptr;
    const Settings &m_s;
    bool m_right = false;
    bool m_bottom = false;
};

//
// Table
//

Table::Table(const Settings &s,
             MD::Table *t,
             QThread *thread,
             bool useHandle,
             const EditorStuff &editor,
             Block *parentBlock,
             QSharedPointer<MD::Document> doc,
             QWidget *parentWidget,
             BlocksPane *pane)
    : Block(s,
            useHandle,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_t(t)
    , m_layout(new QGridLayout(this))
    , m_overlay(new Overlay(s,
                            this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_overlay->hide();
}

Table::~Table() = default;

QSize Table::minimumSizeHint() const
{
    return m_layout->sizeHint();
}

QSize Table::sizeHint() const
{
    return minimumSizeHint();
}

MD::Item *Table::mdItem() const
{
    return m_t;
}

void Table::insertCell(TableCell *c,
                       int row,
                       int column)
{
    m_layout->addWidget(c, row, column);

    Block::appendBlock(c);
}

TableCell *Table::cell(int row,
                       int column) const
{
    if (m_layout->rowCount() > row && m_layout->columnCount() > column) {
        return static_cast<TableCell *>(m_layout->itemAtPosition(row, column)->widget());
    }

    return nullptr;
}

bool Table::insertEditorFor(QWidget *w)
{
    const auto idx = m_layout->indexOf(w);

    if (idx != -1) {
        insertEditorAt(idx);

        return true;
    }

    return false;
}

void Table::insertEditorAt(int idx)
{
    int spanR, spanC;
    m_layout->getItemPosition(idx, &m_editRow, &m_editColumn, &spanR, &spanC);

    if (m_editRow >= 0 && m_editColumn >= 0) {
        auto item = m_layout->itemAtPosition(m_editRow, m_editColumn);

        if (item) {
            m_layout->removeItem(item);
            delete item;

            auto adjustRight = m_editColumn == m_layout->columnCount() - 1;
            auto adjustBottom = m_editRow == m_layout->rowCount() - 1;
            m_overlay->setWidget(editor().m_editorPane);
            m_overlay->setEdges(adjustRight, adjustBottom);
            m_layout->addWidget(m_overlay, m_editRow, m_editColumn);
            m_overlay->show();
            editor().m_editorPane->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
            editor().m_editor->show();
            editor().m_editorPane->show();
            editor().m_editor->setFocus();
            editor().m_editorPane->updateGeometry();
            updateGeometry();
        }
    }
}

void Table::removeEditor()
{
}

QString Table::prepareEdits(QString md)
{
    return md.replace(MD::s_newLineChar, MD::s_spaceChar);
}

void Table::applyEdits(QHash<MD::Item *,
                             Block *> &,
                       QSharedPointer<MD::Document> collectFrom,
                       const QString &wd)
{
    if (collectFrom->items().size() == 2 && collectFrom->items().at(1)->type() == MD::ItemType::Paragraph) {
        if (editor().m_cell) {
            const auto modified =
                *static_cast<MD::Paragraph *>(collectFrom->items().at(1).get()) != *editor().m_cell->mdItem();

            m_layout->removeWidget(m_overlay);
            m_overlay->clearWidget(editor().m_editorPane);
            editor().m_editorPane->setContentsMargins(0, 0, 0, 0);
            editor().m_cell->setParent(this);
            m_layout->addWidget(editor().m_cell, m_editRow, m_editColumn);

            if (modified) {
                blocksPane()->undoStack()->push(new UndoEditCell(settings(),
                                                                 document(),
                                                                 blocksPane(),
                                                                 m_editRow,
                                                                 m_editColumn,
                                                                 m_t,
                                                                 workingThread(),
                                                                 collectFrom,
                                                                 wd));
            } else {
                UndoEditCell command(settings(),
                                     document(),
                                     blocksPane(),
                                     m_editRow,
                                     m_editColumn,
                                     m_t,
                                     workingThread(),
                                     collectFrom,
                                     wd);
                command.redo();
            }

            editor().m_cell->updateFont(settings().m_blockFont);
            editor().m_cell->show();
            editor().m_cell->updateGeometry();
            m_layout->invalidate();
            m_layout->activate();

            updateGeometry();
        }
    }
}

} /* namespace MdEditor */
