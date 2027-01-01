/*
  SPDX-FileCopyrightText: 2025-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "wikipediatoolplugin.h"
#include "wikipediatoolplugindialog.h"
#include "wikipediatoolpluginjob.h"
#include "wikipediatoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(WikipediaToolPlugin, "textautogeneratetext_wikipediatoolplugin.json")

using namespace Qt::Literals::StringLiterals;
WikipediaToolPlugin::WikipediaToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = WikipediaToolUtils::nameToolId();
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The name of wikipedia title."));
        prop.setName(WikipediaToolUtils::propertyTitle());
        mProperties.append(prop);
    }
    mRequired = {WikipediaToolUtils::propertyTitle()};
}

WikipediaToolPlugin::~WikipediaToolPlugin() = default;

QString WikipediaToolPlugin::displayName() const
{
    return i18n("Ask Wikipedia Page from Title");
}

QString WikipediaToolPlugin::description() const
{
    return i18n("Use this tools for getting wikipedia page from title.");
}

void WikipediaToolPlugin::showConfigureDialog(QWidget *parent)
{
    auto dlg = WikipediaToolPluginDialog(this, parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *WikipediaToolPlugin::callTool()
{
    return new WikipediaToolPluginJob(this);
}

int WikipediaToolPlugin::order() const
{
    return 30;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk WikipediaToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory WikipediaToolPlugin::toolCategory() const
{
    return TextToolCategory::Web;
}
#endif

#include "moc_wikipediatoolplugin.cpp"
#include "wikipediatoolplugin.moc"
