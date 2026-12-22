/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockquote.h"
#include "const.h"
#include "utils.h"

// Qt include.
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

namespace MdEditor
{

//
// Blockquote
//

class QuoteMarker : public QWidget
{
public:
    explicit QuoteMarker(QWidget *parent)
        : QWidget(parent)
    {
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    }

    ~QuoteMarker() override = default;

    QSize sizeHint() const override
    {
        return minimumSizeHint();
    }

    QSize minimumSizeHint() const override
    {
        return QSize(s_margin, fontMetrics().lineSpacing());
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setPen(Qt::NoPen);
        p.setBrush(palette().color(QPalette::Highlight));

        p.drawRect(rect());
    }
};

Blockquote::Blockquote(const Settings &s,
                       MD::Blockquote *b,
                       QWidget *parent,
                       QThread *thread,
                       const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       nullptr,
                       true,
                       thread,
                       editor)
    , m_b(b)
{
    auto l = new QHBoxLayout;
    l->setSpacing(s_margin);
    auto m = new QuoteMarker(this);
    l->addWidget(m);
    auto v = new QVBoxLayout;
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(spacingBetweenBlocks(font()));
    l->addLayout(v);

    setChildrenLayout(l, v);
}

Blockquote::~Blockquote() = default;

void Blockquote::updateFont(const QFont &f)
{
    BlocksCollection::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
}

} /* namespace MdEditor */
