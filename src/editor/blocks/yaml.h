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
         QWidget *parent,
         QThread *thread,
         const EditorStuff &editor);
    ~Yaml() override;

    void appendDoc(QSharedPointer<MD::Document> doc);

private:
    Q_DISABLE_COPY(Yaml)

    QVector<QSharedPointer<MD::Document>> m_docs;
    MD::YAMLHeader *m_y = nullptr;
}; // class Yaml

void createYaml(const Settings &s,
                MD::YAMLHeader *y,
                BlocksCollection *parent,
                QThread *thread,
                const EditorStuff &editor);

} /* namespace MdEditor */
