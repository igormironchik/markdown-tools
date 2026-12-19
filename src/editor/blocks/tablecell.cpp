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

namespace MdEditor
{

//
// TableCell
//

TableCell::TableCell(const Settings &s,
                     MD::TableCell *tc,
                     int row,
                     int column,
                     QWidget *parent,
                     QThread *thread)
    : BlocksCollection(s,
                       parent,
                       nullptr,
                       false,
                       thread)
    , m_tc(tc)
    , m_row(row)
    , m_column(column)
{
    auto l = new ParagraphLayout;

    setChildrenLayout(l, l);

    l->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
    l->setSpacing(0);

    QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Expanding);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);
}

TableCell::~TableCell() = default;

QSize TableCell::minimumSizeHint() const
{
    const auto fm = fontMetrics();

    return QSize(s_margin * 2 + fm.averageCharWidth(), s_margin * 2 + fm.lineSpacing());
}

void TableCell::paintEvent(QPaintEvent *e)
{
    QPainter p(this);

    Table *parent = qobject_cast<Table *>(parentWidget());

    bool adjustRight = false;
    bool adjustBottom = false;
    int rowsCount = 1;

    if (parent) {
        QGridLayout *gridLayout = qobject_cast<QGridLayout *>(parent->childrenLayout());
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

    BlocksCollection::paintEvent(e);
}

} /* namespace MdEditor */
