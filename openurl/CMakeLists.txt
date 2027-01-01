# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_definitions(-DTRANSLATION_DOMAIN=\"kaichat-openurl-tool-plugin\")

# Shared by the plugin and the autotests
add_library(openurltoolplugin_static STATIC)
set_target_properties(
    openurltoolplugin_static
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)

ecm_qt_declare_logging_category(openurltoolplugin_static HEADER openurl_tool_debug.h IDENTIFIER OPENURL_TOOL_LOG CATEGORY_NAME org.kde.kaichat.addons.openurlplugin
    DESCRIPTION "KAIChat Addons Open Url Tool Plugin" EXPORT KAICHAT-ADDONS
)

target_sources(
    openurltoolplugin_static
    PRIVATE
        openurltoolpluginjob.h
        openurltoolpluginjob.cpp
        openurltoolutils.h
        openurltoolutils.cpp
)
target_link_libraries(
    openurltoolplugin_static
    PUBLIC
        KF6::TextAutoGenerateText
    PRIVATE
        KF6::CoreAddons
        KF6::I18n
        KF6::Service
        KF6::KIOGui
        KF6::KIOWidgets
)

kcoreaddons_add_plugin(textautogeneratetext_openurltoolplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

target_sources(
    textautogeneratetext_openurltoolplugin
    PRIVATE
        openurltoolplugin.h
        openurltoolplugin.cpp
        openurltoolplugindialog.h
        openurltoolplugindialog.cpp
        openurltoolpluginwidget.h
        openurltoolpluginwidget.cpp
)
target_link_libraries(textautogeneratetext_openurltoolplugin openurltoolplugin_static)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
