/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnoteref.h"
#include "../settings.h"
#include "footnote.h"
#include "utils.h"

// Qt include.
#include <QPainter>

namespace MdEditor
{

//
// FootnoteRef
//

FootnoteRef::FootnoteRef(const Settings &s,
                         const QHash<MD::Item *,
                                     BlockBase *> &hash,
                         QSharedPointer<MD::Document> doc,
                         MD::FootnoteRef *t,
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
    , m_hash(hash)
    , m_doc(doc)
{
}

FootnoteRef::~FootnoteRef() = default;

QSize FootnoteRef::sizeHint() const
{
    return minimumSizeHint();
}

QSize FootnoteRef::minimumSizeHint() const
{
    return QSize(m_width, m_height);
}

int FootnoteRef::baseline() const
{
    return m_baseline;
}

void FootnoteRef::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    if (settings().m_colors.m_enabled) {
        p.setPen(settings().m_colors.m_linkColor);
    } else {
        p.setPen(palette().color(QPalette::Highlight));
    }

    p.setFont(actualFont());

    p.drawText(
        rect(),
        Qt::AlignHCenter | Qt::AlignTop,
        QString::number(static_cast<Footnote *>(m_hash[m_doc->footnotesMap()[m_t->id()].footnote().get()])->number()));
}

void FootnoteRef::updateFont(const QFont &f)
{
    setFont(applyStyles(f, (m_t ? m_t->opts() : 0)));

    calcGeometry();
}

QFont FootnoteRef::actualFont() const
{
    QFont f = font();

    if (f.pointSize() > 0) {
        f.setPointSize(qRound((qreal)f.pointSize() / 1.35));
    } else {
        f.setPixelSize(qRound((qreal)f.pixelSize() / 1.35));
    }

    return f;
}

void FootnoteRef::calcGeometry()
{
    QFontMetrics fm = fontMetrics();
    QFontMetrics afm(actualFont());

    m_width = afm.horizontalAdvance(
        QString::number(static_cast<Footnote *>(m_hash[m_doc->footnotesMap()[m_t->id()].footnote().get()])->number()));
    m_baseline = fm.ascent() + (afm.ascent() - fm.ascent() / 2);
    m_height = m_baseline + fm.descent();

    updateGeometry();
}

} /* namespace MdEditor */
