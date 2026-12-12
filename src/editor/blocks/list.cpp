/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "list.h"
#include "listitem.h"

// md4qt include.
#include <md4qt/src/constants.h>
#include <md4qt/src/doc.h>

// Qt include.
#include <QFontMetrics>
#include <QVBoxLayout>

namespace MdEditor
{

//
// List
//

List::List(const Settings &s,
           MD::List *l,
           QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new QVBoxLayout,
                       true)
    , m_l(l)
{
    int startNumber = -1;

    if (!m_l->items().isEmpty()) {
        auto li = static_cast<MD::ListItem *>(m_l->items().front().get());

        if (li->listType() == MD::ListItem::Ordered) {
            m_startNumber = li->startNumber();
            startNumber = m_startNumber;
        }
    }

    if (startNumber != -1) {
        startNumber += m_l->items().size() - 1;

        m_width = fontMetrics().horizontalAdvance(QString(QString::number(startNumber).length(), QLatin1Char('0'))
                                                  + MD::s_dotChar);
    }
}

List::~List() = default;

void List::appendBlock(BlockBase *child)
{
    if (m_width != -1) {
        auto li = static_cast<ListItem *>(child);
        li->setMarkerWidth(m_width);
        li->setMarkerText(QStringLiteral("%1.").arg(QString::number(m_startNumber++)));
    }

    BlocksCollection::appendBlock(child);
}

} /* namespace MdEditor */
