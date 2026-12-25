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

    setContentsMargins(contentsMargins().left() + spacingBetweenBlocks(font()), 0, 0, 0);

    initLayout();
}

List::~List() = default;

QSize List::sizeHint() const
{
    return minimumSizeHint();
}

QSize List::minimumSizeHint() const
{
    const auto s = Block::sizeHint();
    return QSize(s.width() + spacingBetweenBlocks(font()), s.height());
}

void List::calcMarkerWidth(int number)
{
    m_width =
        fontMetrics().horizontalAdvance(QString(QString::number(number).length(), QLatin1Char('0')) + MD::s_dotChar);
}

void List::init()
{
    Block::init();

    if (m_maxNumber != -1) {
        calcMarkerWidth(m_maxNumber);

        for (auto it = childrenBlocks().begin(), last = childrenBlocks().end(); it != last; ++it) {
            auto li = static_cast<ListItem *>(*it);
            li->setMarkerWidth(m_width);
            li->update();
        }
    }

    update();
}

void List::updateFont(const QFont &f)
{
    Block::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
}

MD::Item *List::mdItem() const
{
    return m_l;
}

void List::appendBlock(Block *child)
{
    if (m_width != -1) {
        auto li = static_cast<ListItem *>(child);
        li->setMarkerWidth(m_width);
        li->setMarkerText(QStringLiteral("%1.").arg(QString::number(m_startNumber++)));
    }

    Block::appendBlock(child);
}

} /* namespace MdEditor */
