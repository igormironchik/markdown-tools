# SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets WebEngineWidgets Concurrent)
find_package(KF${KF_MAJOR_VERSION} ${KF_MIN_VERSION} REQUIRED COMPONENTS
    Sonnet SyntaxHighlighting WidgetsAddons
)
find_package(KF${KF_MAJOR_VERSION} ${KF_MIN_VERSION} COMPONENTS
    IconThemes ColorScheme Config
)
find_package(yaml-cpp REQUIRED)

set(LIB_SRC
	editor.h
	editor.cpp
	mainwindow.h
	mainwindow.cpp
	webview.h
	webview.cpp
	previewpage.h
	previewpage.cpp
	htmldocument.h
	htmldocument.cpp
	find.h
	find.cpp
	find.ui
	findweb.h
	findweb.cpp
	findweb.ui
	gotoline.h
	gotoline.cpp
	gotoline.ui
	fontdlg.h
	fontdlg.cpp
	colorsdlg.h
	colorsdlg.cpp
	syntaxvisitor.cpp
	syntaxvisitor.h
	closebutton.h
	closebutton.cpp
	toc.h
	toc.cpp
	wordwrapdelegate.h
	wordwrapdelegate.cpp
	font.ui
	colors.ui
	colors.h
	colors.cpp
	font.h
	font.cpp
	settings.h
    settings.cpp
    sonnetconfig.h
    sonnetconfig.cpp
    speller.h
    speller.cpp
    editor_settings.h
    editor_settings.cpp
    editor_settings.ui
    const.h
    html.h
    html.cpp
    mainwindow_p.h
    mainwindow_p.cpp
    widgets.h
    widgets.cpp
    preview_settings.h
    preview_settings.cpp
    preview_settings.ui
    blocks/blockspane.cpp
    blocks/blockspane.h
    blocks/block.cpp
    blocks/block.h
    blocks/blockscollector.cpp
    blocks/blockscollector.h
    blocks/blockquote.cpp
    blocks/blockquote.h
    blocks/paragraph.cpp
    blocks/paragraph.h
    blocks/footnote.cpp
    blocks/footnote.h
    blocks/list.cpp
    blocks/list.h
    blocks/listitem.cpp
    blocks/listitem.h
    blocks/table.cpp
    blocks/table.h
    blocks/tablecell.cpp
    blocks/tablecell.h
    blocks/heading.cpp
    blocks/heading.h
    blocks/emoji.cpp
    blocks/emoji.h
    blocks/code.cpp
    blocks/code.h
    blocks/emoji.cpp
    blocks/emoji.h
    blocks/horizontalline.cpp
    blocks/horizontalline.h
    blocks/image.cpp
    blocks/image.h
    blocks/inlinecode.cpp
    blocks/inlinecode.h
    blocks/link.cpp
    blocks/link.h
    blocks/math.cpp
    blocks/math.h
    blocks/rawhtml.cpp
    blocks/rawhtml.h
    blocks/text.cpp
    blocks/text.h
    blocks/yaml.cpp
    blocks/yaml.h
    blocks/footnoteref.cpp
    blocks/footnoteref.h
    blocks/paragraphlayout.cpp
    blocks/paragraphlayout.h
    blocks/busyindicator.cpp
    blocks/busyindicator.h
    blocks/const.h
    blocks/utils.cpp
    blocks/utils.h
    blocks/footnotesline.cpp
    blocks/footnotesline.h
    blocks/itemreplacer.cpp
    blocks/itemreplacer.h
    blocks/linkref.cpp
    blocks/linkref.h)

set(SRC main.cpp)

qt6_add_resources(LIB_SRC resources.qrc)

if(WIN32)
    list(APPEND SRC md-editor.rc)
endif()

link_directories(${MD_PDF_SKIA_BUILD_PATH})

include_directories(${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../3rdparty)

add_library(md-editor-lib STATIC ${LIB_SRC})

target_link_libraries(md-editor-lib
    md4qt::md4qt
    markdown-utils
    KF${KF_MAJOR_VERSION}::SyntaxHighlighting
    KF${KF_MAJOR_VERSION}::SonnetUi
    KF${KF_MAJOR_VERSION}::SonnetCore
    Qt6::WebEngineWidgets
    Qt6::Widgets
    Qt6::Concurrent
    Qt6::Core
    yaml-cpp::yaml-cpp)

add_executable(md-editor WIN32 ${SRC})

if(KF${KF_MAJOR_VERSION}IconThemes_FOUND AND KF${KF_MAJOR_VERSION}ColorScheme_FOUND
    AND KF${KF_MAJOR_VERSION}Config_FOUND)
    list(APPEND ADDITIONAL_TARGETS KF${KF_MAJOR_VERSION}::ConfigCore
        KF${KF_MAJOR_VERSION}::IconThemes KF${KF_MAJOR_VERSION}::ColorScheme)
    target_compile_definitions(md-editor PRIVATE MD_BREEZE)
    target_compile_definitions(md-editor-lib PRIVATE MD_BREEZE)
endif()

install(TARGETS md-editor)

if(WIN32)
    set(WIN_LIBS "Dwmapi")
endif()

target_link_libraries(md-editor
    md-editor-lib
    markdown-utils
    github-release
    KF${KF_MAJOR_VERSION}::SonnetUi
    KF${KF_MAJOR_VERSION}::SonnetCore
    KF${KF_MAJOR_VERSION}::WidgetsAddons
    ${ADDITIONAL_TARGETS}
    Qt6::WebEngineWidgets
    Qt6::Widgets
    Qt6::Core
    ${WIN_LIBS})
