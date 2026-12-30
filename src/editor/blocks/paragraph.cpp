/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "paragraph.h"
#include "const.h"
#include "paragraphlayout.h"
#include "blockspane.h"
#include "../mainwindow.h"

// Qt include.
#include <QApplication>
#include <QCursor>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>

namespace MdEditor
{

//
// Paragraph
//

Paragraph::Paragraph(const Settings &s,
                     MD::Paragraph *p,
                     QThread *thread,
                     bool useHandle,
                     const EditorStuff &editor,
                     Block *parentBlock,
                     QSharedPointer<MD::Document> doc,
                     QWidget *parentWidget,
                     BlocksPane *pane)
    : Block(s,
            useHandle,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_p(p)
{
    connect(this, &Paragraph::updateLayout, this, &Paragraph::onUpdateLayout);

    m_layout.setFirstBaselineListener([this]() {
        this->onFirstBaselineChanged();
    });

    QSizePolicy sp(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);

    setMouseTracking(true);
}

Paragraph::~Paragraph() = default;

void Paragraph::onFirstBaselineChanged()
{
    Q_EMIT firstBaselineChanged();
}

QSize Paragraph::sizeHint() const
{
    return m_layout.optimalSize();
}

QSize Paragraph::minimumSizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.averageCharWidth(), fm.lineSpacing());
}

int Paragraph::firstBaseline() const
{
    return m_layout.firstBaseline();
}

void Paragraph::addBlock(QSharedPointer<InlineBlock> b)
{
    m_layout.addBlock(b);
}

int Paragraph::count() const
{
    return m_layout.count();
}

InlineBlock *Paragraph::blockAt(int index) const
{
    return m_layout.blockAt(index);
}

void Paragraph::clear()
{
    m_layout.clear();
}

int Paragraph::heightForWidth(int w) const
{
    w -= contentsMargins().left();

    return m_layout.heightForWidth(w);
}

void Paragraph::updateFont(const QFont &f)
{
    for (auto i = 0; i < m_layout.count(); ++i) {
        m_layout.blockAt(i)->updateFont(f);
    }

    m_layout.invalidate();
    updateGeometry();
    update();
}

MD::Item *Paragraph::mdItem() const
{
    return m_p;
}

void Paragraph::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);

    m_layout.draw(p);
}

void Paragraph::resizeEvent(QResizeEvent *e)
{
    Block::resizeEvent(e);

    m_layout.setGeometry(contentsRect());

    e->accept();
}

void Paragraph::onUpdateLayout()
{
    m_layout.setGeometry(contentsRect());

    updateGeometry();
}

void Paragraph::mousePressEvent(QMouseEvent *e)
{
    if (e->modifiers() & Qt::ControlModifier) {
        m_linkPressed = true;

        e->accept();
    } else {
        Block::mousePressEvent(e);
    }
}

void Paragraph::mouseMoveEvent(QMouseEvent *e)
{
    if (e->modifiers() & Qt::ControlModifier) {
        auto item = m_layout.itemUnder(e->pos());
        m_layout.setLinkCursorUnder(item ? item->link() : nullptr);

        if (item && item->isLink()) {
            if (item->link()->type() == MD::ItemType::Link) {
                const auto url = static_cast<MD::Link *>(item->link())->url();

                blocksPane()->mainWindow()->pimpl()->showStatusMessage(url);
            } else {

            }

            if (!QApplication::overrideCursor()) {
                QApplication::setOverrideCursor(Qt::PointingHandCursor);
            }
        } else {
            blocksPane()->mainWindow()->pimpl()->showStatusMessage({});

            if (QApplication::overrideCursor()) {
                QApplication::restoreOverrideCursor();
            }
        }
    } else {
        m_layout.setLinkCursorUnder(nullptr);

        blocksPane()->mainWindow()->pimpl()->showStatusMessage({});

        e->ignore();

        if (QApplication::overrideCursor()) {
            QApplication::restoreOverrideCursor();
        }
    }

    update();
}

void Paragraph::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->modifiers() & Qt::ControlModifier && m_linkPressed) {
        m_linkPressed = false;

        auto item = m_layout.itemUnder(e->pos());

        if (item && item->isLink()) {
            if (item->link()->type() == MD::ItemType::Link) {
                blocksPane()->openUrl(static_cast<MD::Link *>(item->link())->url());
            }
        }

        e->accept();
    } else {
        Block::mouseReleaseEvent(e);
    }
}

void Paragraph::leaveEvent(QEvent *e)
{
    m_layout.setLinkCursorUnder(nullptr);

    if (QApplication::overrideCursor()) {
        QApplication::restoreOverrideCursor();
    }

    update();

    Block::leaveEvent(e);
}

} /* namespace MdEditor */
