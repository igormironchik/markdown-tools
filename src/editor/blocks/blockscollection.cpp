/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollection.h"

// Qt include.
#include <QPainter>
#include <QHBoxLayout>
#include <QApplication>
#include <QEnterEvent>
#include <QMouseEvent>
#include <QPalette>
#include <QResizeEvent>

namespace MdEditor
{

//
// Handle
//

static const int s_handleWidth = 15;
static const int s_handleHeight = 25;
static const int s_margin = 3;

class Handle : public QWidget
{
    Q_OBJECT

public:
    Handle(QWidget *parent)
        : QWidget(parent)
    {
        setBackgroundRole(QPalette::Base);
        setAutoFillBackground(true);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }

    ~Handle() override = default;

    QSize sizeHint() const override
    {
        return minimumSizeHint();
    }

    QSize minimumSizeHint() const override
    {
        return QSize(s_handleWidth, m_height);
    }

public Q_SLOTS:
    void enableDrawing(bool on)
    {
        m_drawHandle = on;

        update();
    }

    void setHeight(int h)
    {
        m_height = h;

        adjustSize();

        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        if (m_drawHandle) {
            QPainter p(this);
            drawHandle(&p);
        }
    }

    void mousePressEvent(QMouseEvent *e) override
    {

    }

    void mouseMoveEvent(QMouseEvent *e) override
    {

    }

    void mouseReleaseEvent(QMouseEvent *e) override
    {

    }

private:
    void drawHandle(QPainter *p)
    {
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        p->setPen(Qt::NoPen);
        p->setBrush(qApp->palette().color(QPalette::Window));
        p->drawRoundedRect(rect(), s_margin, s_margin);
        p->restore();
    }

private:
    bool m_drawHandle = false;
    int m_height = s_handleHeight;
};

//
// BlocksCollection
//

BlocksCollection::BlocksCollection(QWidget *parent,
                                   QLayout *l,
                                   bool useHandle)
    : BlockBase(parent)
    , m_childrenLayout(l)
    , m_layout(useHandle ? new QHBoxLayout(this) : nullptr)
    , m_handle(useHandle ? new Handle(this) : nullptr)
{
    if (m_layout) {
        m_layout->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
        m_layout->setSpacing(s_margin);

        m_layout->addWidget(m_handle);
    }

    if (m_childrenLayout) {
        m_childrenLayout->setContentsMargins(0, 0, 0, 0);
        m_childrenLayout->setSpacing(0);

        if (m_layout) {
            m_layout->addLayout(m_childrenLayout);
        } else {
            setLayout(m_childrenLayout);
        }
    }

    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
}

BlocksCollection::~BlocksCollection() = default;

void BlocksCollection::setChildrenLayout(QLayout *l)
{
    l->setContentsMargins(0, 0, 0, 0);
    l->setSpacing(0);

    if (m_layout) {
        m_layout->addLayout(l);
    } else {
        setLayout(l);
    }
}

void BlocksCollection::appendBlock(BlockBase *child)
{
    child->setParent(this);
    m_children.append(child);

    if (m_childrenLayout) {
        m_childrenLayout->addWidget(child);
    }

    adjustSize();
    update();
}

void BlocksCollection::insertBlockAt(qsizetype idx,
                                     BlockBase *child)
{
    child->setParent(this);
    m_children.insert(idx, child);

    if (m_childrenLayout) {
        QLayoutItem *tmp;
        while ((tmp = m_childrenLayout->takeAt(0)) != nullptr) {
            delete tmp;
        }

        for (const auto &w : std::as_const(childrenBlocks())) {
            m_childrenLayout->addWidget(w);
        }
    }

    adjustSize();
    update();
}

BlockBase *BlocksCollection::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);

    if (m_childrenLayout) {
        m_childrenLayout->removeWidget(ret);
    }

    ret->setParent(nullptr);

    adjustSize();
    update();

    return ret;
}

qsizetype BlocksCollection::blockIndex(BlockBase *child)
{
    return m_children.indexOf(child);
}

QVector<BlockBase *> &BlocksCollection::childrenBlocks()
{
    return m_children;
}

const QVector<BlockBase *> &BlocksCollection::childrenBlocks() const
{
    return m_children;
}

void BlocksCollection::enterEvent(QEnterEvent *e)
{
    if (m_handle) {
        m_handle->enableDrawing(true);
    }

    e->accept();
}

void BlocksCollection::leaveEvent(QEvent *e)
{
    if (m_handle) {
        m_handle->enableDrawing(false);
    }

    e->accept();
}

void BlocksCollection::resizeEvent(QResizeEvent *e)
{
    if (m_handle) {
        m_handle->setHeight(e->size().height());
    }

    e->accept();
}

} /* namespace MdEditor */

#include "blockscollection.moc"
