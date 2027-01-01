# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

macro(add_openurl_test _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(
        ${_source}
        ${_name}.h
        TEST_NAME ${_name}
        NAME_PREFIX "openurl-"
        LINK_LIBRARIES
            Qt::Test
            openurltoolplugin_static
    )
endmacro()

add_openurl_test(openurltoolutilstest.cpp)
add_openurl_test(openurltoolpluginjobtest.cpp)
