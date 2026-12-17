/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "font.h"

// Qt include.
#include <QCheckBox>

namespace MdEditor
{

//
// FontPage
//

FontPage::FontPage(QWidget *parent)
    : QWidget(parent)
{
    m_ui.setupUi(this);
}

Ui::FontPage &FontPage::ui()
{
    return m_ui;
}

QFont FontPage::editorFont() const
{
    QFont f = m_ui.fontComboBox->currentFont();
    f.setPointSize(m_ui.fontSize->value());

    return f;
}

QFont FontPage::blockFont() const
{
    QFont f = m_ui.viewFontComboBox->currentFont();
    f.setPointSize(m_ui.viewFontSize->value());

    return f;
}

void FontPage::initWithFonts(const QFont &editorFont,
                             const QFont &blockFont)
{
    m_ui.fontComboBox->setCurrentFont(editorFont);
    m_ui.fontSize->setValue(editorFont.pointSize());
    m_ui.viewFontComboBox->setCurrentFont(blockFont);
    m_ui.viewFontSize->setValue(blockFont.pointSize());
}

} /* namespace MdEditor */
