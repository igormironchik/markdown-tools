/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "code.h"
#include "../settings.h"

// md4qt include.
#include <md4qt/src/constants.h>
#include <md4qt/src/doc.h>

// Qt include.
#include <QPainter>

namespace MdEditor
{

//
// Code
//

Code::Code(const Settings &s,
           MD::Code *c,
           QThread *thread,
           const EditorStuff &editor,
           Block *parentBlock,
           QSharedPointer<MD::Document> doc,
           QWidget *parentWidget,
           BlocksPane *pane)
    : Block(s,
            true,
            thread,
            editor,
            parentBlock,
            doc,
            parentWidget,
            pane)
    , m_c(c)
    , m_lines(m_c->text().split(MD::s_newLineChar,
                                Qt::KeepEmptyParts))
    , m_codeSyntax(new MdPdf::Syntax)
{
    connect(this, &Code::updateLayout, this, &Code::onUpdateLayout);
    calcGeometry();

    QSizePolicy sp(QSizePolicy::Preferred, QSizePolicy::Fixed);
    sp.setHeightForWidth(false);
    setSizePolicy(sp);
}

Code::~Code() = default;

void Code::calcGeometry()
{
    int width = 0;

    const auto fm = QFontMetrics(settings().m_font);

    for (const auto &l : std::as_const(m_lines)) {
        width = std::max(width, fm.horizontalAdvance(l));
    }

    m_size = QSize(width, fm.lineSpacing() * m_lines.size());

    setMinimumHeight(m_size.height());
    setMinimumWidth(m_size.width());
}

void Code::onUpdateLayout()
{
    updateGeometry();
}

void Code::paintEvent(QPaintEvent *e)
{
    Block::paintEvent(e);

    QPainter p(this);

    if (settings().m_colors.m_drawCodeBackground && settings().m_colors.m_enabled) {
        p.setPen(Qt::NoPen);
        p.setBrush(m_codeSyntax->theme().editorColor(KSyntaxHighlighting::Theme::CodeFolding));
        p.drawRect(rect().adjusted(contentsMargins().left(), 0, 0, 0));
    }

    const auto lh = fontMetrics().lineSpacing();

    if (!m_c->syntax().isEmpty() && settings().m_colors.m_codeThemeEnabled && settings().m_colors.m_enabled) {
        const auto theme = m_codeSyntax->theme();

        qsizetype line = 0;
        qsizetype pos = 0;
        int y = fontMetrics().ascent();
        int x = contentsRect().x();

        for (auto i = 0; i < m_colored.size(); ++i) {
            auto f = font();
            p.setFont(f);

            for (auto j = line; j < m_colored[i].line; ++j) {
                if (pos < m_lines[j].length()) {
                    p.drawText(x, y, m_lines[j].sliced(pos));
                }

                y += lh;
                pos = 0;
                x = contentsRect().x();
            }

            line = m_colored[i].line;

            const auto str = m_lines[line].sliced(pos, m_colored[i].startPos - pos);
            p.drawText(x, y, str);
            x += QFontMetrics(f).horizontalAdvance(str);

            if (m_colored[i].endPos >= 0) {
                pos = m_colored[i].startPos;
                const auto str = m_lines[line].sliced(pos, m_colored[i].endPos - pos + 1);
                f.setBold(m_colored[i].format.isBold(theme));
                f.setItalic(m_colored[i].format.isItalic(theme));
                p.setFont(f);
                p.setPen(m_colored[i].format.textColor(theme));

                p.drawText(x, y, str);
                x += QFontMetrics(f).horizontalAdvance(str);
                pos = m_colored[i].endPos + 1;
            } else {
                pos = 0;
            }
        }

        p.setPen(m_codeSyntax->theme().textColor(KSyntaxHighlighting::Theme::TextStyle::Normal));

        for (; line < m_lines.size(); ++line) {
            if (pos < m_lines[line].length()) {
                p.drawText(x, y, m_lines[line].sliced(pos));
            }

            pos = 0;
            y += lh;
        }
    } else {
        if (settings().m_colors.m_codeThemeEnabled && settings().m_colors.m_enabled) {
            p.setPen(m_codeSyntax->theme().textColor(KSyntaxHighlighting::Theme::TextStyle::Normal));
        }

        auto y = fontMetrics().ascent();

        for (auto i = 0; i < m_lines.size(); ++i) {
            p.drawText(contentsRect().x(), y, m_lines[i]);
            y += lh;
        }
    }
}

void Code::init()
{
    m_codeSyntax->setTheme(m_codeSyntax->themeForName(settings().m_colors.m_codeTheme));

    if (!m_c->syntax().isEmpty() && settings().m_colors.m_codeThemeEnabled && settings().m_colors.m_enabled) {
        m_codeSyntax->setDefinition(m_codeSyntax->definitionForName(m_c->syntax().toLower()));

        m_colored = m_codeSyntax->prepare(m_lines);
    }

    Block::init();
}

void Code::updateFont(const QFont &)
{
    setFont(settings().m_font);

    calcGeometry();

    updateGeometry();
}

MD::Item *Code::mdItem() const
{
    return m_c;
}

} /* namespace MdEditor */
