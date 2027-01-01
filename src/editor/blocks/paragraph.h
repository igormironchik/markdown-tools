/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"
#include "paragraphlayout.h"

namespace MD
{

class Paragraph;

}

namespace MdEditor
{

//
// Paragraph
//

//! Paragraph.
class Paragraph : public Block
{
    Q_OBJECT

public:
    Paragraph(const Settings &s,
              MD::Paragraph *p,
              QThread *thread,
              bool useHandle,
              const EditorStuff &editor,
              Block *parentBlock,
              QSharedPointer<MD::Document> doc,
              QWidget *parentWidget,
              BlocksPane *pane);
    ~Paragraph() override;

    int firstBaseline() const override;

    void addBlock(QSharedPointer<InlineBlock> b);
    int count() const;
    InlineBlock *blockAt(int index) const;
    void clear();

    int heightForWidth(int w) const override;
    void updateFont(const QFont &f) override;
    MD::Item *mdItem() const override;

    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void leaveEvent(QEvent *e) override;

private Q_SLOTS:
    void onUpdateLayout();

private:
    void onFirstBaselineChanged();

private:
    Q_DISABLE_COPY(Paragraph)

    MD::Paragraph *m_p = nullptr;
    ParagraphLayout m_layout;
    bool m_linkPressed = false;
}; // class Paragraph

} /* namespace MdEditor */
