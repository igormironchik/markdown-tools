/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "yaml.h"
#include "../settings.h"
#include "blockscollector.h"
#include "const.h"
#include "list.h"
#include "listitem.h"
#include "table.h"
#include "tablecell.h"
#include "text.h"

// md4qt include.
#include <md4qt/src/yaml_parser.h>

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// yaml-cpp include.
#include <yaml-cpp/yaml.h>

// Qt include.
#include <QVBoxLayout>

namespace MdEditor
{

QSharedPointer<MD::Document> parseCell(QString data,
                                       const Settings &s)
{
    MD::Parser p;
    setPlugins(p, s.m_pluginsCfg, true);
    QTextStream stream(&data);
    return p.parse(stream, QString(), QString());
}

QSharedPointer<MD::Document> appendToCollection(QString data,
                                                const Settings &s,
                                                BlocksCollection *parent,
                                                QThread *thread,
                                                bool skipTopLevel,
                                                const EditorStuff &editor)
{
    const auto doc = parseCell(data, s);

    if (doc->items().size() > 1) {
        auto p = dynamic_cast<MD::Block *>(doc->items().at(1).get());

        if (p) {
            QHash<MD::Item *, BlockBase *> hash;

            BlocksCollector c;
            c.collect(hash, s, p, parent, thread, skipTopLevel, false, editor);

            return doc;
        }
    }

    return nullptr;
}

QSharedPointer<MD::Document> insertCell(QString data,
                                        const Settings &s,
                                        int row,
                                        int column,
                                        Table *parent,
                                        QThread *thread,
                                        const EditorStuff &editor)
{
    auto cell = new TableCell(s, nullptr, row, column, parent, thread, editor);

    const auto doc = appendToCollection(data, s, cell, thread, true, editor);

    if (doc) {
        parent->insertCell(cell, row, column);

        return doc;
    }

    return nullptr;
}

class BlockCell : public TableCell
{
public:
    BlockCell(const Settings &s,
              int row,
              int column,
              QWidget *parent,
              QThread *thread,
              const EditorStuff &editor)
        : TableCell(s,
                    nullptr,
                    row,
                    column,
                    parent,
                    thread,
                    editor)
    {
        auto l = new QVBoxLayout;

        setChildrenLayout(l, l);

        l->setContentsMargins(s_margin, s_margin, s_margin, s_margin);
    }

    ~BlockCell() override = default;
};

void yamlToTable(const YAML::Node &node,
                 const Settings &s,
                 MD::YAMLHeader *y,
                 BlocksCollection *parent,
                 QThread *thread,
                 Yaml *yaml,
                 bool first,
                 bool createParent,
                 int row,
                 int column,
                 const EditorStuff &editor)
{
    auto oldParent = static_cast<Yaml *>(parent);

    switch (node.Type()) {
    case YAML::NodeType::Map: {
        if (createParent) {
            auto cell = new BlockCell(s, row, column, parent, thread, editor);
            oldParent->insertCell(cell, row, column);
            parent = cell;
        }

        auto widget = (first ? yaml : new Yaml(s, y, parent, thread, editor));

        if (!first) {
            row = 0;
        }

        for (auto it = node.begin(), last = node.end(); it != last; ++it) {
            const auto doc =
                insertCell(QString::fromStdString(it->first.as<std::string>()), s, row, 0, widget, thread, editor);

            if (doc) {
                yaml->appendDoc(doc);
            }

            yamlToTable(it->second, s, y, widget, thread, yaml, false, true, row, 1, editor);

            ++row;
        }

        parent->appendBlock(widget);
    } break;

    case YAML::NodeType::Scalar: {
        if (createParent) {
            auto cell = new TableCell(s, nullptr, row, column, parent, thread, editor);
            oldParent->insertCell(cell, row, column);
            parent = cell;
        }

        auto doc = appendToCollection(QString::fromStdString(node.Scalar()), s, parent, thread, createParent, editor);

        if (doc) {
            yaml->appendDoc(doc);
        }
    } break;

    case YAML::NodeType::Sequence: {
        if (createParent) {
            auto cell = new BlockCell(s, row, column, parent, thread, editor);
            oldParent->insertCell(cell, row, column);
            parent = cell;
        }

        auto list = new List(s, nullptr, parent, thread, false, editor);

        for (auto it = node.begin(), last = node.end(); it != last; ++it) {
            auto li = new ListItem(s, nullptr, list, thread, false, editor);
            list->appendBlock(li);
            yamlToTable(*it, s, y, li, thread, yaml, false, false, row, column, editor);
        }

        parent->appendBlock(list);
    } break;

    default:
        break;
    }
}

//
// Yaml
//

Yaml::Yaml(const Settings &s,
           MD::YAMLHeader *y,
           QWidget *parent,
           QThread *thread,
           const EditorStuff &editor)
    : Table(s,
            nullptr,
            parent,
            thread,
            false,
            editor)
    , m_y(y)
{
}

Yaml::~Yaml() = default;

void Yaml::appendDoc(QSharedPointer<MD::Document> doc)
{
    m_docs.append(doc);
}

void createYaml(const Settings &s,
                MD::YAMLHeader *y,
                BlocksCollection *parent,
                QThread *thread,
                const EditorStuff &editor)
{
    if (!y->yaml().isEmpty()) {
        auto yaml = new Yaml(s, y, parent, thread, editor);
        yaml->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);

        try {
            yamlToTable(YAML::Load(y->yaml().toStdString()), s, y, parent, thread, yaml, true, false, 0, 0, editor);
        } catch (const YAML::Exception &) {
            while (!yaml->childrenBlocks().isEmpty()) {
                yaml->takeBlockAt(0)->deleteLater();
            }
            auto text = new Text(s, QObject::tr("Syntax Error in YAML"), nullptr, yaml, nullptr, thread, editor);
            yaml->appendBlock(text);
            parent->appendBlock(yaml);
        }
    }
}

} /* namespace MdEditor */
