/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "fontdlg.h"
#include "font.h"

// Qt include.
#include <QSize>

namespace MdEditor
{

//
// FontDlg
//

FontDlg::FontDlg(const QFont &editorFont,
                 const QFont &blockFont,
                 QWidget *parent)
    : MdUtils::DlgWheelFilter(parent)
{
    setWindowTitle(tr("Font"));

    m_page = new FontPage(this);
    addPage(m_page, {});
    m_page->initWithFonts(editorFont, blockFont);

    setFaceType(KPageDialog::Plain);

    installFilterForChildren(this);

    m_page->ui().m_scrollArea->setFrameStyle(QFrame::NoFrame);

    auto s = m_page->ui().m_scrollAreaWidgetContents->sizeHint();
    m_page->ui().m_scrollAreaWidgetContents->setMinimumWidth(s.width());
    m_page->ui().m_scrollAreaWidgetContents->setMinimumHeight(s.height());
    s.setHeight(s.height()
                + m_page->layout()->contentsMargins().top()
                + m_page->layout()->contentsMargins().bottom()
                + m_page->ui().m_scrollArea->frameWidth() * 2);
    s.setWidth(s.width()
               + m_page->layout()->contentsMargins().left()
               + m_page->layout()->contentsMargins().right()
               + m_page->ui().m_scrollArea->frameWidth() * 2);
    m_page->setMinimumWidth(s.width());
    m_page->setMinimumHeight(s.height());

    adjustSize();
}

QFont FontDlg::editorFont() const
{
    return m_page->editorFont();
}

QFont FontDlg::blockFont() const
{
    return m_page->blockFont();
}

} /* namespace MdEditor */
