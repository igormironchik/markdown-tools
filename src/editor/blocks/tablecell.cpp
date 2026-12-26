/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "tablecell.h"
#include "../settings.h"
#include "const.h"
#include "paragraphlayout.h"
#include "table.h"

// Qt include.
#include <QGridLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

namespace MdEditor
{

//
// TableCell
//

TableCell::TableCell(const Settings &s,
                     MD::TableCell *tc,
                     int row,
                     int column,
                     QThread *thread,
                     const EditorStuff &editor,
                     Block *parentBlock,
                     QSharedPointer<MD::Document> doc,
                     QWidget *parentWidget,
                     BlocksPane *pane)
    : Paragraph(s,
                nullptr,
                thread,
                false,
                editor,
                parentBlock,
                doc,
                parentWidget,
                pane)
    , m_tc(tc)
    , m_row(row)
    , m_column(column)
{
    setContentsMargins(s_margin, s_margin, s_margin, s_margin);
}

TableCell::~TableCell() = default;

QSize TableCell::minimumSizeHint() const
{
    const auto s = Paragraph::sizeHint();
    return QSize(s.width() + s_margin * 2, s.height() + s_margin * 2);
}

QSize TableCell::sizeHint() const
{
    return minimumSizeHint();
}

int TableCell::heightForWidth(int w) const
{
    return Paragraph::heightForWidth(w - s_margin * 2) + s_margin * 2;
}

MD::Item *TableCell::mdItem() const
{
    return m_tc;
}

void TableCell::paintEvent(QPaintEvent *e)
{
    QPainter p(this);

    bool adjustRight = false;
    bool adjustBottom = false;
    int rowsCount = 1;

    if (parentWidget()) {
        QGridLayout *gridLayout = qobject_cast<QGridLayout *>(parentWidget()->layout());
        if (gridLayout) {
            rowsCount = gridLayout->rowCount();
            const auto idx = gridLayout->indexOf(this);

            if (idx != -1) {
                int row, column, rowSpan, columnSpan;
                gridLayout->getItemPosition(idx, &row, &column, &rowSpan, &columnSpan);

                adjustRight = column == gridLayout->columnCount() - 1;
                adjustBottom = row == gridLayout->rowCount() - 1;
            }
        }
    }

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_tableColor);

        if (m_row == 0 && rowsCount > 1) {
            p.setBrush(palette().color(QPalette::Highlight));
        } else {
            p.setBrush(palette().color(QPalette::Base));
        }
    } else {
        p.setPen(palette().color(QPalette::Text));
        p.setBrush(palette().color(QPalette::Base));
    }

    p.drawRect(rect().adjusted(0, 0, adjustRight ? -1 : 0, adjustBottom ? -1 : 0));

    Paragraph::paintEvent(e);
}

} /* namespace MdEditor */
