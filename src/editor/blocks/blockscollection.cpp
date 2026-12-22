/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollection.h"
#include "const.h"

// Qt include.
#include <QApplication>
#include <QEnterEvent>
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QResizeEvent>
#include <QStyleHints>

namespace MdEditor
{

//
// Handle
//

static const int s_handleWidth = 12;
static const int s_handleHeight = 5;

class Handle : public QWidget
{
    Q_OBJECT

public:
    Handle(QWidget *parent)
        : QWidget(parent)
    {
        setBackgroundRole(QPalette::Base);
        setAutoFillBackground(true);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

        setVisible(false);
    }

    ~Handle() override = default;

    QSize sizeHint() const override
    {
        return minimumSizeHint();
    }

    QSize minimumSizeHint() const override
    {
        return QSize(s_handleWidth, s_handleHeight);
    }

public Q_SLOTS:
    void enableDrawing(bool on)
    {
        if (m_drawHandle != on) {
            m_drawHandle = on;
            setVisible(on);
            update();
        }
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
        static const QString s_text = QString(2, QChar(0x205D));

        p->setFont(QApplication::font());
        p->setRenderHint(QPainter::Antialiasing);
        p->setPen(Qt::NoPen);
        const auto isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);
        p->setBrush(palette().color(isDark ? QPalette::Light : QPalette::Dark));
        p->drawRoundedRect(rect(), s_margin, s_margin);
        p->setPen(palette().color(QPalette::WindowText));
        p->drawText(rect(), Qt::AlignCenter, s_text);
    }

private:
    bool m_drawHandle = false;
};

//
// BlocksCollection
//

BlocksCollection::BlocksCollection(const Settings &s,
                                   QWidget *parent,
                                   QLayout *l,
                                   bool useHandle,
                                   QThread *thread,
                                   const EditorStuff &editor)
    : BlockBase(s,
                parent,
                thread,
                editor)
    , m_childrenLayout(l)
    , m_layout(useHandle ? new QHBoxLayout(this) : nullptr)
    , m_handle(useHandle ? new Handle(this) : nullptr)
{
    if (m_layout) {
        m_layout->setContentsMargins(0, 0, 0, 0);
        m_layout->setSpacing(s_margin);

        m_layout->addWidget(m_handle);
    }

    if (m_childrenLayout) {
        m_childrenLayout->setSpacing(0);

        setBaseLayout(m_childrenLayout);
    }

    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
}

BlocksCollection::~BlocksCollection() = default;

void BlocksCollection::setBaseLayout(QLayout *l)
{
    l->setContentsMargins(0, 0, 0, 0);

    if (m_layout) {
        if (m_baseLayout) {
            m_layout->removeItem(m_baseLayout);
            m_baseLayout->deleteLater();
        }

        m_layout->addLayout(l);
    } else {
        if (layout()) {
            delete layout();
        }

        setLayout(l);
    }

    m_baseLayout = l;
}

void BlocksCollection::setChildrenLayout(QLayout *l,
                                         QLayout *forAppending)
{
    setBaseLayout(l);

    m_childrenLayout = forAppending;
}

QLayout *BlocksCollection::childrenLayout() const
{
    return m_childrenLayout;
}

void BlocksCollection::init()
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->init();
    }

    BlockBase::init();
}

int BlocksCollection::firstBaseline() const
{
    return (!childrenBlocks().isEmpty() ? childrenBlocks().front()->firstBaseline() : -1);
}

void BlocksCollection::updateWorkingDir(const QString &wd)
{
    for (auto i = 0; i < m_children.size(); ++i) {
        m_children[i]->updateWorkingDir(wd);
    }

    BlockBase::updateWorkingDir(wd);
}

void BlocksCollection::appendBlock(BlockBase *child)
{
    child->setParent(this);
    m_children.append(child);

    if (m_children.size() == 1) {
        connect(child, &BlockBase::firstBaselineChanged, this, &BlocksCollection::firstBaselineChanged);
    }

    if (m_childrenLayout) {
        m_childrenLayout->addWidget(child);
    }

    updateGeometry();
    update();
}

void BlocksCollection::insertBlockAt(qsizetype idx,
                                     BlockBase *child)
{
    child->setParent(this);
    m_children.insert(idx, child);

    if (m_children.size() == 1) {
        connect(child, &BlockBase::firstBaselineChanged, this, &BlocksCollection::firstBaselineChanged);
    }

    if (m_childrenLayout) {
        QLayoutItem *tmp;
        while ((tmp = m_childrenLayout->takeAt(0)) != nullptr) {
            delete tmp;
        }

        for (const auto &w : std::as_const(childrenBlocks())) {
            m_childrenLayout->addWidget(w);
        }
    }

    updateGeometry();
    update();
}

BlockBase *BlocksCollection::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    disconnect(ret, &BlockBase::firstBaselineChanged, this, 0);

    if (m_childrenLayout) {
        m_childrenLayout->removeWidget(ret);
    }

    ret->setParent(nullptr);

    updateGeometry();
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

} /* namespace MdEditor */

#include "blockscollection.moc"
