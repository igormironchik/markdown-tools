/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "table.h"

// md4qt include.
#include <md4qt/src/doc.h>

namespace MD
{

class YAMLHeader;

}

namespace MdEditor
{

//
// Yaml
//

//! Yaml.
class Yaml : public Table
{
    Q_OBJECT

public:
    Yaml(const Settings &s,
         MD::YAMLHeader *y,
         QThread *thread,
         const EditorStuff &editor,
         Block *parentBlock,
         QSharedPointer<MD::Document> doc,
         QWidget *parentWidget,
         BlocksPane *pane);
    ~Yaml() override;

    void appendDoc(QSharedPointer<MD::Document> doc);

    void initDefaultLayout();

    MD::Item *mdItem() const override;

private:
    Q_DISABLE_COPY(Yaml)

    QVector<QSharedPointer<MD::Document>> m_docs;
    MD::YAMLHeader *m_y = nullptr;
}; // class Yaml

void createYaml(const Settings &s,
                MD::YAMLHeader *y,
                Block *parent,
                QThread *thread,
                const EditorStuff &editor,
                QSharedPointer<MD::Document> doc,
                qsizetype &idx,
                BlocksPane *pane,
                const QString &wd);

} /* namespace MdEditor */
