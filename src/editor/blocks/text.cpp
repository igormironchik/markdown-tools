/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "text.h"
#include "../settings.h"
#include "const.h"
#include "utils.h"

// md4qt include.
#include <md4qt/src/constants.h>
#include <md4qt/src/doc.h>

// Qt include.
#include <QFontMetrics>
#include <QPainter>

namespace MdEditor
{

//
// Text
//

Text::Text(const Settings &s,
           const QString &word,
           MD::Text *t,
           MD::Link *inLink,
           QThread *thread,
           QWidget *parent)
    : InlineBlock(s,
                  inLink,
                  thread,
                  parent)
    , m_t(t)
    , m_word(word)
{
}

Text::~Text() = default;

QSize Text::size() const
{
    return m_size;
}

void Text::calcGeometry()
{
    QFontMetrics fm(font());

    auto width = fm.horizontalAdvance(m_word);
    auto height = fm.lineSpacing();

    m_size = QSize(width, height);
}

void Text::appendSpace()
{
    m_word.append(MD::s_spaceChar);
}

void Text::draw(QPainter &p)
{
    p.save();
    p.setFont(font());

    if (isLink()) {
        if (settings().m_colors.m_enabled) {
            p.setPen(settings().m_colors.m_linkColor);
        }
    }

    p.drawText(rect(), Qt::AlignCenter, m_word);
    p.restore();
}

void Text::updateFont(const QFont &font)
{
    InlineBlock::updateFont(applyStyles(font, (m_t ? m_t->opts() : 0)));

    calcGeometry();
}

int Text::baseline() const
{
    return QFontMetrics(font()).ascent();
}

} /* namespace MdEditor */
