/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockscollection.h"

namespace MD
{

class ListItem;

}

namespace MdEditor
{

class Marker;

//
// ListItem
//

//! ListItem.
class ListItem : public BlocksCollection
{
    Q_OBJECT

public:
    ListItem(const Settings &s,
             MD::ListItem *li,
             QWidget *parent,
             QThread *thread,
             bool useHandle = true);
    ~ListItem() override;

    void setMarkerWidth(int w);
    void setMarkerText(const QString &t);
    void setMarkerFont(const QFont &f);

    QSize minimumSizeHint() const override;

    void updateFont(const QFont &f) override;

private Q_SLOTS:
    void onFirstBaselineChanged();

private:
    Q_DISABLE_COPY(ListItem)

    MD::ListItem *m_li = nullptr;
    Marker *m_marker = nullptr;
}; // class ListItem

} /* namespace MdEditor */
