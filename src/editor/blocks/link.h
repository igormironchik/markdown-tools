/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QFont>
#include <QRect>

QT_BEGIN_NAMESPACE
class QThread;
QT_END_NAMESPACE

namespace MD
{

class Link;

}

namespace MdEditor
{

class Settings;

//
// InlineBlock
//

//! Base element in paragraph.
class InlineBlock
{
public:
    InlineBlock(const Settings &s,
                MD::Link *l,
                QThread *thread,
                QWidget *parent);
    virtual ~InlineBlock();

    //! \return Whether this is a link?
    bool isLink() const;
    //! \return Baseline offset from top (positive number).
    virtual int baseline() const;
    //! \return Current settings.
    const Settings &settings() const;
    //! Init.
    virtual void init();
    //! Update font.
    virtual void updateFont(const QFont &font);
    //! \return Size.
    virtual QSize size() const;
    //! Draw element.
    virtual void draw(QPainter &p);
    //! \return Current font.
    const QFont &font() const;
    //! \return Rectangle.
    const QRect &rect() const;
    //! Set rectangle.
    void setRect(const QRect &r);
    //! \return Parent widget.
    QWidget *parentWidget() const;
    //! Update working directory.
    virtual void updateWorkingDir(const QString &wd);
    //! \return Height for the given width.
    virtual int heightForWidth(int w) const;
    //! \return Working thread.
    QThread *workingThread() const;
    //! Try to resize.
    virtual void tryResize(int width);

private:
    QFont m_font;
    QRect m_rect;
    MD::Link *m_l = nullptr;
    const Settings &m_settings;
    QThread *m_workingThread = nullptr;
    QWidget *m_parent = nullptr;
}; // class InlineBlock

} /* namespace MdEditor */
