/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QWidget>

// md-editor include.
#include "ui_font.h"

namespace MdEditor
{

//
// FontPage
//

//! Settings page with font settings.
class FontPage : public QWidget
{
    Q_OBJECT

public:
    explicit FontPage(QWidget *parent = nullptr);
    ~FontPage() override = default;

    //! \return UI component.
    Ui::FontPage &ui();
    //! \return Current editor font.
    QFont editorFont() const;
    //! \return Current block font.
    QFont blockFont() const;
    //! Init UI with fonts.
    void initWithFonts(const QFont &editorFont,
                       const QFont &blockFont);

private:
    Q_DISABLE_COPY(FontPage)

    Ui::FontPage m_ui;
}; // class FontPage

} /* namespace MdEditor */
