/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "footnotesline.h"
#include "utils.h"

// Qt include.
#include <QHBoxLayout>
#include <QPainter>
#include <QStyleOptionFrame>

namespace MdEditor
{

class Line : public BlockBase
{
public:
    Line(const Settings &s,
         QWidget *parent,
         QThread *thread,
         const EditorStuff &editor)
        : BlockBase(s,
                    parent,
                    thread,
                    editor)
    {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    }

    ~Line() override = default;

    QSize sizeHint() const override
    {
        return minimumSizeHint();
    }

    QSize minimumSizeHint() const override
    {
        static const int s_min = 10;

        return QSize(s_min, heightForWidth(s_min));
    }

    int heightForWidth(int) const override
    {
        return spacingBetweenBlocks(font());
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);

        QStyleOptionFrame opt;
        opt.initFrom(this);
        opt.rect = QRect(rect().x(), rect().y() + rect().height() / 2, rect().width(), 1);
        opt.frameShape = QFrame::HLine;
        opt.lineWidth = 1;
        opt.midLineWidth = 0;
        opt.state = QStyle::State_Sunken;

        style()->drawPrimitive(QStyle::PE_Frame, &opt, &p, this);
    }
};

//
// FootnotesLine
//

FootnotesLine::FootnotesLine(const Settings &s,
                             QWidget *parent,
                             QThread *thread,
                             bool useHandle,
                             const EditorStuff &editor)
    : BlocksCollection(s,
                       parent,
                       new QHBoxLayout,
                       useHandle,
                       thread,
                       editor)
{
    appendBlock(new Line(s, this, thread, editor));
}

FootnotesLine::~FootnotesLine() = default;

} /* namespace MdEditor */
