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
                                     Block *> &hash,
                         QSharedPointer<MD::Document> doc,
                         MD::FootnoteRef *t,
                         MD::Link *inLink,
                         QThread *thread,
                         QWidget *parent)
    : InlineBlock(s,
                  inLink,
                  thread,
                  parent)
    , m_t(t)
    , m_hash(hash)
    , m_doc(doc)
{
}

FootnoteRef::~FootnoteRef() = default;

int FootnoteRef::baseline() const
{
    return m_baseline;
}

QSize FootnoteRef::size() const
{
    return m_size;
}

bool FootnoteRef::isPartOfLink(MD::Item *l) const
{
    return (isLink() ? InlineBlock::isPartOfLink(l) : (m_t ? m_t == l : false));
}

MD::Item *FootnoteRef::link() const
{
    return (isLink() ? InlineBlock::link() : m_t);
}

void FootnoteRef::draw(QPainter &p,
                       bool highlightLink)
{
    p.save();
    if (settings().m_colors.m_enabled) {
        p.setPen(linkColor());
    } else {
        p.setPen(parentWidget()->palette().color(QPalette::Highlight));
    }

    p.setFont(actualFont());

    p.drawText(
        rect(),
        Qt::AlignHCenter | Qt::AlignTop,
        QString::number(static_cast<Footnote *>(m_hash[m_doc->footnotesMap()[m_t->id()].footnote().get()])->number()));

    drawUnderline(p, highlightLink);
    p.restore();
}

void FootnoteRef::updateFont(const QFont &f)
{
    InlineBlock::updateFont(applyStyles(f, (m_t ? m_t->opts() : 0)));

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
    QFontMetrics fm(font());
    QFontMetrics afm(actualFont());

    auto width = afm.horizontalAdvance(
        QString::number(static_cast<Footnote *>(m_hash[m_doc->footnotesMap()[m_t->id()].footnote().get()])->number()));
    m_baseline = fm.ascent() + (afm.ascent() - fm.ascent() / 2);
    auto height = m_baseline + fm.descent();

    m_size = QSize(width, height);
}

} /* namespace MdEditor */
