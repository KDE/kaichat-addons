# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

macro(add_fileinfo_test _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(
        ${_source}
        ${_name}.h
        TEST_NAME ${_name}
        NAME_PREFIX "fileinfo-"
        LINK_LIBRARIES
            Qt::Test
            fileinfotoolplugin_static
            KF6::CoreAddons
    )
endmacro()

add_fileinfo_test(fileinfotoolutilstest.cpp)
add_fileinfo_test(fileinfotoolpluginjobtest.cpp)
