/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnote.h"
#include "../settings.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// Footnote
//

Footnote::Footnote(const Settings &s,
                   int number,
                   int maxNumber,
                   MD::Footnote *f,
                   QThread *thread,
                   const EditorStuff &editor,
                   Block *parentBlock,
                   QSharedPointer<MD::Document> doc,
                   QWidget *parentWidget,
                   BlocksPane *pane)
    : ListItem(s,
               nullptr,
               thread,
               false,
               editor,
               parentBlock,
               doc,
               parentWidget,
               pane)
    , m_f(f)
    , m_number(number)
    , m_maxNumber(maxNumber)
{
}

Footnote::~Footnote() = default;

void Footnote::calcMarkerWidth()
{
    m_width = fontMetrics().horizontalAdvance(QString(QString::number(m_maxNumber).length(), QLatin1Char('0'))
                                              + MD::s_dotChar);
}

int Footnote::number() const
{
    return m_number;
}

MD::Item *Footnote::mdItem() const
{
    return m_f;
}

void Footnote::init()
{
    Block::init();

    auto f = settings().m_blockFont;
    f.setBold(true);
    setFont(f);

    calcMarkerWidth();
    setMarkerText(QStringLiteral("%1.").arg(QString::number(m_number)));
    setMarkerWidth(m_width);

    update();
}

} /* namespace MdEditor */
