/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "fileinfotoolplugin.h"
#include "fileinfotoolplugindialog.h"
#include "fileinfotoolpluginjob.h"
#include "fileinfotoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
using namespace Qt::Literals::StringLiterals;
K_PLUGIN_CLASS_WITH_JSON(FileInfoToolPlugin, "textautogeneratetext_fileinfotoolplugin.json")

FileInfoToolPlugin::FileInfoToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = FileInfoToolUtils::nameToolId();
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(
            kli18n("The absolute path ('~' is allowed) of the local file or folder to describe. If only its name is known, find its path "
                   "first with search_file_tool."));
        prop.setName(FileInfoToolUtils::propertyPath());
        mProperties.append(prop);
    }
    mRequired = {FileInfoToolUtils::propertyPath()};
}

FileInfoToolPlugin::~FileInfoToolPlugin() = default;

QString FileInfoToolPlugin::displayName() const
{
    return i18n("File Information");
}

QString FileInfoToolPlugin::description() const
{
    return i18n("Use this tool to get information about a local file or folder: type, size, MIME type, permissions, owner and dates.");
}

void FileInfoToolPlugin::showConfigureDialog(QWidget *parent)
{
    FileInfoToolPluginDialog dlg(this, parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *FileInfoToolPlugin::callTool()
{
    return new FileInfoToolPluginJob(this);
}

int FileInfoToolPlugin::order() const
{
    return 30;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk FileInfoToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

QString FileInfoToolPlugin::iconName() const
{
    return u"document-properties"_s;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory FileInfoToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "fileinfotoolplugin.moc"
#include "moc_fileinfotoolplugin.cpp"
