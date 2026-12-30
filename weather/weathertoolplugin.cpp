/*
  SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "weathertoolplugin.h"
#include "weathertoolplugindialog.h"
#include "weathertoolpluginjob.h"
#include "weathertoolpluginutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(WeatherToolPlugin, "textautogeneratetext_weatherplugin.json")

using namespace Qt::Literals::StringLiterals;
WeatherToolPlugin::WeatherToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "weather_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The name of the city"));
        prop.setName(WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::City));
        mProperties.append(prop);
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The information that we need"));
        prop.setName(WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::WeatherInfo));
        prop.setTypeElements({
            WeatherToolPluginUtils::convertWeatherEnumToString(WeatherToolPluginUtils::Full),
            WeatherToolPluginUtils::convertWeatherEnumToString(WeatherToolPluginUtils::Temperature),
            WeatherToolPluginUtils::convertWeatherEnumToString(WeatherToolPluginUtils::Humidity),
            WeatherToolPluginUtils::convertWeatherEnumToString(WeatherToolPluginUtils::Pressure),
            WeatherToolPluginUtils::convertWeatherEnumToString(WeatherToolPluginUtils::UVIndex),
        });

        mProperties.append(prop);
    }
    mRequired = {WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::City),
                 WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::WeatherInfo)};
}

WeatherToolPlugin::~WeatherToolPlugin() = default;

QString WeatherToolPlugin::displayName() const
{
    return i18n("Ask Weather Report");
}

QString WeatherToolPlugin::description() const
{
    return i18n("Use this tool to get the current weather for a city");
}

void WeatherToolPlugin::showConfigureDialog(QWidget *parent)
{
    WeatherToolPluginDialog dlg(this, parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *WeatherToolPlugin::callTool()
{
    return new WeatherToolPluginJob(this);
}

int WeatherToolPlugin::order() const
{
    return 30;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk WeatherToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory WeatherToolPlugin::toolCategory() const
{
    return TextToolCategory::Web;
}
#endif

#include "moc_weathertoolplugin.cpp"
#include "weathertoolplugin.moc"
