/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QFont>
#include <QScopedPointer>

// utils include.
#include "utils/dlg_filter_wheel.h"

namespace MdEditor
{

class FontPage;

//
// FontDlg
//

//! Font dialog.
class FontDlg : public MdUtils::DlgWheelFilter
{
    Q_OBJECT

public:
    FontDlg(const QFont &editorFont,
            const QFont &blockFont,
            QWidget *parent);
    ~FontDlg() override = default;

    //! \return Current editor font.
    QFont editorFont() const;
    //! \return Current block font.
    QFont blockFont() const;

private:
    Q_DISABLE_COPY(FontDlg)

    FontPage *m_page;
}; // class FontDlg

} /* namespace MdEditor */
