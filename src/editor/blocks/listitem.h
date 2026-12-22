/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "block.h"

namespace MD
{

class ListItem;

}

namespace MdEditor
{

//
// ListItem
//

//! ListItem.
class ListItem : public Block
{
    Q_OBJECT

    static const int s_radius = 3;

public:
    ListItem(const Settings &s,
             MD::ListItem *li,
             QThread *thread,
             bool useHandle,
             const EditorStuff &editor,
             QWidget *parent);
    ~ListItem() override;

    void setMarkerWidth(int w);
    void setMarkerText(const QString &t);
    void setMarkerFont(const QFont &f);

    void updateFont(const QFont &f) override;

protected:
    void paintEvent(QPaintEvent *) override;

private Q_SLOTS:
    void onFirstBaselineChanged();

private:
    Q_DISABLE_COPY(ListItem)

    MD::ListItem *m_li = nullptr;
    int m_markerWidth = s_radius * 2;
    int m_markerHeight = s_radius * 2;
    QString m_text;
}; // class ListItem

} /* namespace MdEditor */
