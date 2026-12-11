/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"

// Qt include.
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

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
        return QSize(m_markerWidth, m_markerHeight);
    }

    void setMarkerWidth(int w)
    {
        m_markerWidth = w;
        m_markerHeight = fontMetrics().lineSpacing();
    }

    void setMarkerText(const QString &t)
    {
        m_text = t;
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        if (m_text.isEmpty()) {
            p.setPen(Qt::NoPen);
            p.setBrush(palette().color(QPalette::Highlight));
            p.drawEllipse(rect());
        } else {
            p.drawText(rect(), Qt::AlignCenter, m_text);
        }
    }

private:
    int m_markerWidth = 5;
    int m_markerHeight = 5;
    QString m_text;
};

//
// ListItem
//

ListItem::ListItem(MD::ListItem *li,
                   QWidget *parent)
    : BlocksCollection(parent,
                       nullptr,
                       true)
    , m_li(li)
    , m_marker(new Marker(this))
{
    auto l = new QHBoxLayout;
    l->setSpacing(3);
    l->addWidget(m_marker);
    auto c = new QVBoxLayout;
    l->addLayout(c);

    setChildrenLayout(l, c);
}

ListItem::~ListItem() = default;

void ListItem::setMarkerWidth(int w)
{
    m_marker->setMarkerWidth(w);
}

void ListItem::setMarkerText(const QString &t)
{
    m_marker->setMarkerText(t);
}

} /* namespace MdEditor */
