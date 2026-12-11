/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"

// Qt include.
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>

namespace MdEditor
{

class Marker : public QWidget
{
public:
    Marker(QWidget *parent)
        : QWidget(parent)
    {
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }

    ~Marker() override = default;

    QSize sizeHint() const override
    {
        return QSize(5, 5);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        p.setPen(Qt::NoPen);
        p.setBrush(palette().color(QPalette::Highlight));
        p.drawEllipse(rect());
    }
};

//
// ListItem
//

ListItem::ListItem(MD::ListItem *li,
                   QWidget *parent)
    : BlocksCollection(parent, nullptr, true)
    , m_li(li)
{
    auto l = new QHBoxLayout;
    l->setSpacing(3);
    auto m = new Marker(this);
    l->addWidget(m);
    auto c = new QVBoxLayout;
    l->addLayout(c);

    setChildrenLayout(l, c);
}

ListItem::~ListItem() = default;

} /* namespace MdEditor */
