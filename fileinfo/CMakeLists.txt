# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_definitions(-DTRANSLATION_DOMAIN=\"kaichat-fileinfo-tool-plugin\")

# Shared by the plugin and the autotests
add_library(fileinfotoolplugin_static STATIC)
set_target_properties(
    fileinfotoolplugin_static
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)

ecm_qt_declare_logging_category(fileinfotoolplugin_static HEADER fileinfo_tool_debug.h IDENTIFIER FILEINFO_TOOL_LOG CATEGORY_NAME org.kde.kaichat.addons.fileinfoplugin
    DESCRIPTION "KAIChat Addons File Info Tool Plugin" EXPORT KAICHAT-ADDONS
)

target_sources(
    fileinfotoolplugin_static
    PRIVATE
        fileinfotoolpluginjob.h
        fileinfotoolpluginjob.cpp
        fileinfotoolutils.h
        fileinfotoolutils.cpp
)
target_link_libraries(
    fileinfotoolplugin_static
    PUBLIC
        KF6::TextAutoGenerateText
    PRIVATE
        KF6::CoreAddons
        KF6::I18n
)

kcoreaddons_add_plugin(textautogeneratetext_fileinfotoolplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

target_sources(
    textautogeneratetext_fileinfotoolplugin
    PRIVATE
        fileinfotoolplugin.h
        fileinfotoolplugin.cpp
        fileinfotoolplugindialog.h
        fileinfotoolplugindialog.cpp
        fileinfotoolpluginwidget.h
        fileinfotoolpluginwidget.cpp
)
target_link_libraries(textautogeneratetext_fileinfotoolplugin fileinfotoolplugin_static)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
