/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "math.h"
#include "../settings.h"

// Qt include.
#include <QPainter>

// MicroTeX include.
#include <latex.h>
#include <platform/qt/graphic_qt.h>
#include <utils/exceptions.h>

namespace MdEditor
{

static const int s_min = 25;

//
// Math
//

Math::Math(const Settings &s,
           MD::Math *m,
           QWidget *parent,
           MD::Link *inLink,
           QThread *thread,
           const EditorStuff &editor)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread,
                  editor)
    , m_m(m)
{
    initPixmap();
}

Math::~Math() = default;

void Math::initPixmap()
{
    try {
        const qreal fontSizePx = settings().m_blockFont.pixelSize() > 0
            ? settings().m_blockFont.pixelSize()
            : qRound(settings().m_blockFont.pointSizeF() * logicalDpiY() / 72.0);

        auto render = std::unique_ptr<tex::TeXRender>(
            tex::LaTeX::parse(m_m->expr().toStdWString(), 0, fontSizePx, qRound(fontSizePx / 3.0), tex::black));

        m_expr = QPixmap(render->getWidth(), render->getHeight());
        m_expr.fill(Qt::transparent);
        QPainter painter(&m_expr);
        painter.setRenderHint(QPainter::Antialiasing, true);
        tex::Graphics2D_qt g2(&painter);
        render->draw(g2, 0, 0);
        m_baseline = (m_m->isInline() ? qRound(render->getBaseline() * render->getHeight()) : render->getHeight());
    } catch (const tex::ex_tex &) {
        m_expr = QPixmap(s_min, s_min);
        m_expr.fill(Qt::red);
        m_baseline = s_min;
    }

    updateGeometry();
    update();
}

bool Math::isInline() const
{
    return m_m->isInline();
}

int Math::baseline() const
{
    return m_baseline;
}

void Math::updateFont(const QFont &f)
{
    InlineBlock::updateFont(f);

    initPixmap();
}

QSize Math::minimumSizeHint() const
{
    return m_expr.size();
}

QSize Math::sizeHint() const
{
    return minimumSizeHint();
}

int Math::heightForWidth(int) const
{
    return m_expr.height();
}

void Math::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawPixmap((rect().width() - m_expr.width()) / 2, 0, m_expr);
}

} /* namespace MdEditor */
