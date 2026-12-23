/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// Qt include.
#include <QApplication>
#include <QCommandLineParser>
#include <QScreen>
#include <QString>
#include <QTranslator>
#include <QWebEngineUrlScheme>

// md-editor include.
#include "mainwindow.h"

// utils include.
#include "utils/utils.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// MicroTeX include.
#include <latex.h>

#ifdef MD_BREEZE
#include <KIconTheme>
#endif

// Qt include.
#include <QLoggingCategory>

int main(int argc,
         char **argv)
{
#ifdef MD_BREEZE
    KIconTheme::initTheme();
#endif

    QWebEngineUrlScheme qrc("qrc");
    qrc.setFlags(QWebEngineUrlScheme::CorsEnabled | QWebEngineUrlScheme::FetchApiAllowed);
    qrc.setSyntax(QWebEngineUrlScheme::Syntax::Path);
    QWebEngineUrlScheme::registerScheme(qrc);

    QApplication app(argc, argv);

    qRegisterMetaType<MdPdf::PluginsCfg>();

    initTheme(app);

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Markdown editor and viewer."));
    parser.addHelpOption();
    parser.addPositionalArgument(QStringLiteral("markdown"), QStringLiteral("Markdown file to open."));
    QCommandLineOption mode(
        QStringList()
            << "m"
            << "mode",
        QStringLiteral("Mode of the application."),
        QStringLiteral("%1|%2|%3").arg(MdEditor::s_editingMode, MdEditor::s_previewMode, MdEditor::s_blocksMode));
    QCommandLineOption all(QStringList()
                               << "a"
                               << "all",
                           QStringLiteral("Load all linked Markdown files."));
    QCommandLineOption workingDir(QStringList()
                                      << "w"
                                      << "working-directory",
                                  QStringLiteral("Use set working directory."),
                                  QStringLiteral("dir"));
    parser.addOption(mode);
    parser.addOption(all);
    parser.addOption(workingDir);

    parser.process(app);

    const auto args = parser.positionalArguments();

    const auto fileName = (args.isEmpty() ? QString() : args.at(0));

    initSharedResources();
    Q_INIT_RESOURCE(resources);

    tex::LaTeX::init("res");

    QTranslator appTranslator;
    const auto locale = QLocale::system();

    if (!hasEnglish(locale.uiLanguages())) {
        if (appTranslator.load(locale, QStringLiteral("md_"), QString(), QStringLiteral(":/tr/"))) {
            QApplication::installTranslator(&appTranslator);
        }
    }

    QIcon appIcon(QStringLiteral(":/pics/icon_256x256.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_128x128.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_64x64.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_48x48.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_32x32.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_24x24.png"));
    appIcon.addFile(QStringLiteral(":/pics/icon_16x16.png"));
    app.setWindowIcon(appIcon);

    QLoggingCategory::setFilterRules("qt.text.font.db=false");

    MdEditor::MainWindow w;
    const auto screenSize = app.primaryScreen()->availableGeometry().size();
    w.resize(qRound((double)screenSize.width() * 0.85), qRound((double)screenSize.height() * 0.85));

    if (parser.isSet(mode) && parser.value(mode) == MdEditor::s_previewMode && fileName.isEmpty()) {
        qDebug() << QStringLiteral("File name was not specified.");

        return 0;
    }

    if (parser.isSet(all) && fileName.isEmpty()) {
        qDebug() << QStringLiteral("File name was not specified.");

        return 0;
    }

    MdEditor::StartupState state;
    state.m_fileName = fileName;
    state.m_workingDir = parser.value(workingDir);
    state.m_loadAllLinked = parser.isSet(all);
    state.m_mode = parser.isSet(mode) ? parser.value(mode) : QString();

    w.setStartupState(state);

    w.show();
    w.readCfg();

    const auto ret = QApplication::exec();

    tex::LaTeX::release();

    return ret;
}
