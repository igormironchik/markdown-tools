/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// Qt include.
#include <QLayout>
#include <QList>
#include <QRect>
#include <QStyle>

namespace MdEditor
{

//
// ParagraphLayout
//

class ParagraphLayout : public QLayout
{
    Q_OBJECT

Q_SIGNALS:
    void firstBaselineChanged() const;

public:
    explicit ParagraphLayout(QWidget *parent = nullptr,
                             int margin = -1);
    ~ParagraphLayout() override;

    void addItem(QLayoutItem *item) override;
    Qt::Orientations expandingDirections() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    int count() const override;
    QLayoutItem *itemAt(int index) const override;
    QSize minimumSize() const override;
    void setGeometry(const QRect &rect) override;
    QSize sizeHint() const override;
    QLayoutItem *takeAt(int index) override;
    void invalidate() override;

    int firstBaseline() const;

private:
    int doLayout(const QRect &rect,
                 bool test) const;

    QVector<QLayoutItem *> m_items;
    int m_cachedWidth = -1;
    int m_cachedHeight = -1;
    int m_firstBaseline = -1;
}; // class ParagraphLayout

} /* namespace MdEditor */
