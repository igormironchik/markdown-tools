/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "blockbase.h"
#include "blockscollector.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// Qt include.
#include <QApplication>
#include <QScopedValueRollback>
#include <QSpacerItem>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(QWidget *parent)
    : BlocksCollection(parent,
                       new QVBoxLayout,
                       false)
{
}

BlocksPane::~BlocksPane() = default;

const QString &BlocksPane::docName() const
{
    return m_docName;
}

QString BlocksPane::markdownContent() const
{
    return QString();
}

void BlocksPane::setSettings(const Settings &s)
{
    m_settings = &s;

    setPlugins(m_parser, m_settings->m_pluginsCfg, true);
}

void BlocksPane::load(const QString &fileName,
                      const QString &markdown,
                      const QString &wd)
{
    stop();

    setUpdatesEnabled(false);

    if (layout()) {
        layout()->setEnabled(false);
    }

    QString tmpString = markdown;
    QTextStream stream(&tmpString);

    m_doc = m_parser.parse(stream, wd, fileName);

    BlocksCollector c;
    c.collect(*m_settings, m_doc, this);

    if (layout()) {
        layout()->setEnabled(true);
        layout()->activate();
    }

    adjustSize();
    setUpdatesEnabled(true);
}

void BlocksPane::stop()
{
    setUpdatesEnabled(false);

    if (layout()) {
        layout()->setEnabled(false);
    }

    int i = 0;

    while (!childrenBlocks().isEmpty()) {
        takeBlockAt(0)->deleteLater();

        if (++i == 10) {
            QApplication::processEvents();
            i = 0;
        }
    }

    if (layout()) {
        layout()->setEnabled(true);
        layout()->activate();
    }

    adjustSize();
    setUpdatesEnabled(true);
}

} /* namespace MdEditor */
