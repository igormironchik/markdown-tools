/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "code.h"
#include "../settings.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/syntax.h>

// md4qt include.
#include <md4qt/src/doc.h>
#include <md4qt/src/constants.h>

// Qt include.
#include <QPainter>

namespace MdEditor
{

//
// Code
//

Code::Code(const Settings &s,
           MD::Code *c,
           QWidget *parent)
    : BlockBase(s,
                parent)
    , m_c(c)
    , m_lines(m_c->text().split(MD::s_newLineChar, Qt::KeepEmptyParts))
    , m_codeSyntax(new MdPdf::Syntax)
{
}

Code::~Code() = default;

void Code::init()
{
    m_codeSyntax->setTheme(m_codeSyntax->themeForName(settings().m_colors.m_codeTheme));
}

QSize Code::sizeHint() const
{
    return minimumSizeHint();
}

QSize Code::minimumSizeHint() const
{
    const auto lh = fontMetrics().lineSpacing();

    return QSize(10, lh * m_lines.size());
}

void Code::paintEvent(QPaintEvent *)
{
    const auto lh = fontMetrics().lineSpacing();

    QPainter p(this);

    if (!m_c->syntax().isEmpty() && settings().m_colors.m_codeThemeEnabled) {
        m_codeSyntax->setDefinition(m_codeSyntax->definitionForName(m_c->syntax().toLower()));

        if (settings().m_colors.m_drawCodeBackground) {
            p.setPen(Qt::NoPen);
            p.setBrush(m_codeSyntax->theme().editorColor(KSyntaxHighlighting::Theme::CodeFolding));
            p.drawRect(rect());
        }

        const auto colored = m_codeSyntax->prepare(m_lines);

        for (auto i = 0; i < colored.size(); ++i) {
            const auto theme = m_codeSyntax->theme();

            const auto color = colored[i].format.textColor(theme);
            const auto italic = colored[i].format.isItalic(theme);
            const auto bold = colored[i].format.isBold(theme);


        }
    }
    else {
        QTextOption o;
        o.setWrapMode(QTextOption::NoWrap);
        o.setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        p.drawText(rect(), m_c->text(), o);
    }
}

} /* namespace MdEditor */
