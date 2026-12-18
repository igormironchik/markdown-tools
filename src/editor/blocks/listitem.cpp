/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "listitem.h"
#include "const.h"
#include "utils.h"

// Qt include.
#include <QHBoxLayout>
#include <QPainter>
#include <QPalette>
#include <QVBoxLayout>

namespace MdEditor
{

class Marker : public QWidget
{
    Q_OBJECT

    static const int s_radius = 3;

public:
    Marker(QWidget *parent)
        : QWidget(parent)
    {
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

        m_markerHeight = fontMetrics().lineSpacing() / 2 + s_radius;
    }

    ~Marker() override = default;

    QSize sizeHint() const override
    {
        return minimumSizeHint();
    }

    QSize minimumSizeHint() const override
    {
        return QSize(m_markerWidth, m_markerHeight);
    }

    void setMarkerWidth(int w)
    {
        m_markerWidth = w;
        m_markerHeight = fontMetrics().lineSpacing();

        updateGeometry();
    }

    void setMarkerText(const QString &t)
    {
        m_text = t;
    }

public Q_SLOTS:
    void setBaseline(int b)
    {
        if (m_text.isEmpty()) {
            m_markerHeight = b / 2 + s_radius * 2;
        } else {
            m_markerHeight = b;
        }

        updateGeometry();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        if (m_text.isEmpty()) {
            p.setPen(Qt::NoPen);
            p.setBrush(palette().color(QPalette::Highlight));
            const auto r = rect();
            p.drawEllipse(QRect(r.left(), r.bottom() - s_radius * 2, s_radius * 2, s_radius * 2));
        } else {
            p.drawText(rect().x() + rect().width() - fontMetrics().horizontalAdvance(m_text), height(), m_text);
        }
    }

private:
    int m_markerWidth = s_radius * 2;
    int m_markerHeight = s_radius * 2;
    QString m_text;
};

//
// ListItem
//

ListItem::ListItem(const Settings &s,
                   MD::ListItem *li,
                   QWidget *parent,
                   QThread *thread,
                   bool useHandle)
    : BlocksCollection(s,
                       parent,
                       nullptr,
                       useHandle,
                       thread)
    , m_li(li)
    , m_marker(new Marker(this))
{
    auto l = new QHBoxLayout;
    l->setSpacing(s_margin);
    auto v = new QVBoxLayout;
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);
    v->addWidget(m_marker);
    v->addItem(new QSpacerItem(0, 0, QSizePolicy::Fixed, QSizePolicy::Expanding));
    l->addLayout(v);
    auto c = new QVBoxLayout;
    l->addLayout(c);

    setChildrenLayout(l, c);

    c->setSpacing(spacingBetweenBlocks(font()));

    connect(this, &ListItem::firstBaselineChanged, this, &ListItem::onFirstBaselineChanged);
}

ListItem::~ListItem() = default;

QSize ListItem::minimumSizeHint() const
{
    const auto fm = fontMetrics();

    const auto c = BlocksCollection::minimumSizeHint();

    return QSize(std::max(fm.averageCharWidth(), c.width()), std::max(fm.lineSpacing(), c.height()));
}

void ListItem::updateFont(const QFont &f)
{
    BlocksCollection::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
}

void ListItem::onFirstBaselineChanged()
{
    m_marker->setBaseline(firstBaseline());
}

void ListItem::setMarkerWidth(int w)
{
    m_marker->setMarkerWidth(w);
}

void ListItem::setMarkerText(const QString &t)
{
    m_marker->setMarkerText(t);
}

void ListItem::setMarkerFont(const QFont &f)
{
    m_marker->setFont(f);
}

} /* namespace MdEditor */

#include "listitem.moc"
