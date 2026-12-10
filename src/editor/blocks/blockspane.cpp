/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "blockbase.h"

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(QWidget *parent)
    : QWidget(parent)
    , m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    QSizePolicy policy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    policy.setHeightForWidth(true);
    setSizePolicy(policy);
}

BlocksPane::~BlocksPane() = default;

void BlocksPane::appendBlock(BlockBase *child)
{
    child->setParent(this);
    m_children.append(child);
    m_layout->addWidget(child);

    adjustSize();
    update();
}

void BlocksPane::insertBlockAt(qsizetype idx,
                               BlockBase *child)
{
    child->setParent(this);
    m_children.insert(idx, child);
    m_layout->insertWidget(idx, child);

    adjustSize();
    update();
}

BlockBase *BlocksPane::takeBlockAt(qsizetype idx)
{
    auto ret = m_children.takeAt(idx);
    m_layout->removeWidget(ret);
    ret->setParent(nullptr);

    adjustSize();
    update();

    return ret;
}

qsizetype BlocksPane::blockIndex(BlockBase *child)
{
    return m_children.indexOf(child);
}

QSize BlocksPane::sizeHint() const
{
    return minimumSizeHint();
}

QSize BlocksPane::minimumSizeHint() const
{
    static const int s_defaultWidth = 100;

    return QSize(s_defaultWidth, heightForWidth(s_defaultWidth));
}

const QString &BlocksPane::docName() const
{
    return m_docName;
}

QString BlocksPane::markdownContent() const
{
    return QString();
}

void BlocksPane::load(const QString &path,
                      const QString &markdown,
                      const QString &wd)
{
}

void BlocksPane::stop()
{
    while (!m_children.isEmpty()) {
        takeBlockAt(0)->deleteLater();
    }
}

} /* namespace MdEditor */
