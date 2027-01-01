/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "openurltoolplugin.h"
#include "openurltoolplugindialog.h"
#include "openurltoolpluginjob.h"
#include "openurltoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
using namespace Qt::Literals::StringLiterals;
K_PLUGIN_CLASS_WITH_JSON(OpenUrlToolPlugin, "textautogeneratetext_openurltoolplugin.json")

OpenUrlToolPlugin::OpenUrlToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = OpenUrlToolUtils::nameToolId();
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("An http or https URL, or an absolute local file path ('~' is allowed), to open."));
        prop.setName(OpenUrlToolUtils::propertyUrl());
        mProperties.append(prop);
    }
    mRequired = {OpenUrlToolUtils::propertyUrl()};
}

OpenUrlToolPlugin::~OpenUrlToolPlugin() = default;

QString OpenUrlToolPlugin::displayName() const
{
    return i18n("Open URL or File");
}

QString OpenUrlToolPlugin::description() const
{
    return i18n("Use this tool to open a URL or a file with the default application.");
}

void OpenUrlToolPlugin::showConfigureDialog(QWidget *parent)
{
    OpenUrlToolPluginDialog dlg(this, parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *OpenUrlToolPlugin::callTool()
{
    return new OpenUrlToolPluginJob(this);
}

int OpenUrlToolPlugin::order() const
{
    return 30;
}
#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk OpenUrlToolPlugin::risk() const
{
    return TextToolRisk::Execute;
}
#endif
QString OpenUrlToolPlugin::confirmationDetails(const QList<TextAutoGenerateText::TextAutoGenerateReply::ToolCallArgument> &arguments) const
{
    for (const auto &argument : arguments) {
        if (argument.keyTool == OpenUrlToolUtils::propertyUrl()) {
            return OpenUrlToolUtils::confirmationDetails(argument.value);
        }
    }
    return TextAutoGenerateTextToolPlugin::confirmationDetails(arguments);
}

QString OpenUrlToolPlugin::iconName() const
{
    return u"open-link"_s;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory OpenUrlToolPlugin::toolCategory() const
{
    return TextToolCategory::Web;
}
#endif

#include "moc_openurltoolplugin.cpp"
#include "openurltoolplugin.moc"
