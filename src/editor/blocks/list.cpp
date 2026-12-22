/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "list.h"
#include "../settings.h"
#include "listitem.h"
#include "utils.h"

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
           QWidget *parent,
           QThread *thread,
           bool useHandle,
           const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       new QVBoxLayout,
                       useHandle,
                       thread,
                       editor)
    , m_l(l)
{
    auto f = font();
    f.setBold(true);

    if (m_l) {
        if (!m_l->items().isEmpty()) {
            auto li = static_cast<MD::ListItem *>(m_l->items().front().get());

            if (li->listType() == MD::ListItem::Ordered) {
                m_startNumber = li->startNumber();
                m_maxNumber = m_startNumber;
            }
        }

        if (m_maxNumber != -1) {
            m_maxNumber += m_l->items().size() - 1;

            calcMarkerWidth(m_maxNumber);
        }
    }

    childrenLayout()->setSpacing(spacingBetweenBlocks(font()));

    setContentsMargins(spacingBetweenBlocks(font()), 0, 0, 0);
}

List::~List() = default;

void List::calcMarkerWidth(int number)
{
    m_width =
        fontMetrics().horizontalAdvance(QString(QString::number(number).length(), QLatin1Char('0')) + MD::s_dotChar);
}

void List::init()
{
    BlocksCollection::init();

    auto f = settings().m_blockFont;
    f.setBold(true);

    if (m_maxNumber != -1) {
        calcMarkerWidth(m_maxNumber);

        for (auto it = childrenBlocks().begin(), last = childrenBlocks().end(); it != last; ++it) {
            auto li = static_cast<ListItem *>(*it);
            li->setMarkerWidth(m_width);
            li->setMarkerFont(f);
        }
    }
}

void List::updateFont(const QFont &f)
{
    BlocksCollection::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));

    setContentsMargins(spacingBetweenBlocks(f), 0, 0, 0);
}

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
