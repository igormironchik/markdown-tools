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
           QWidget *parent,
           MD::Link *inLink,
           QThread *thread,
           const EditorStuff &editor)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread,
                  editor)
    , m_t(t)
    , m_word(word)
{
}

Text::~Text() = default;

QSize Text::sizeHint() const
{
    return minimumSizeHint();
}

QSize Text::minimumSizeHint() const
{
    return QSize(m_width, m_height);
}

void Text::calcGeometry()
{
    QFontMetrics fm = fontMetrics();

    m_width = fm.horizontalAdvance(m_word);
    m_height = fm.lineSpacing();

    updateGeometry();
}

void Text::appendSpace()
{
    m_word.append(MD::s_spaceChar);
}

void Text::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    if (isLink()) {
        if (settings().m_colors.m_enabled) {
            p.setPen(settings().m_colors.m_linkColor);
        }
    }

    p.drawText(rect(), Qt::AlignCenter, m_word);
}

void Text::updateFont(const QFont &font)
{
    setFont(applyStyles(font, (m_t ? m_t->opts() : 0)));

    calcGeometry();
}

int Text::baseline() const
{
    return fontMetrics().ascent();
}

} /* namespace MdEditor */
