/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockspane.h"
#include "blockbase.h"
#include "blockscollector.h"
#include "const.h"
#include "utils.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// Qt include.
#include <QApplication>
#include <QDir>
#include <QScopedValueRollback>
#include <QSpacerItem>
#include <QStackedWidget>
#include <QThread>
#include <QVBoxLayout>

namespace MdEditor
{

//
// BlocksPane
//

BlocksPane::BlocksPane(const Settings &s,
                       QWidget *parent)
    : BlocksCollection(s,
                       parent,
                       new QVBoxLayout,
                       false,
                       nullptr)
    , m_workingThread(new QThread(this))
{
    childrenLayout()->setSpacing(spacingBetweenBlocks(font()));
    childrenLayout()->setContentsMargins(s_margin, s_margin, s_margin, s_margin);

    QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);

    m_workingThread->start();
}

BlocksPane::~BlocksPane()
{
    m_workingThread->quit();
    m_workingThread->wait();
}

const QString &BlocksPane::docName() const
{
    return m_docName;
}

QString BlocksPane::markdownContent() const
{
    return QString();
}

void BlocksPane::init()
{
    setPlugins(m_parser, settings().m_pluginsCfg, true);

    BlocksCollection::init();
}

void BlocksPane::updateFont(const QFont &f)
{
    BlocksCollection::updateFont(f);

    childrenLayout()->setSpacing(spacingBetweenBlocks(f));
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

    m_docName = wd + QDir::separator() + fileName;

    QString tmpString = markdown;
    QTextStream stream(&tmpString);

    m_doc = m_parser.parse(stream, wd, fileName);

    BlocksCollector c;
    c.collect(m_hash, settings(), m_doc, this, m_workingThread);

    init();

    if (layout()) {
        layout()->setEnabled(true);
        layout()->activate();
    }

    updateGeometry();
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

    updateGeometry();
    setUpdatesEnabled(true);
}

} /* namespace MdEditor */
