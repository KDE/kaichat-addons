/*
  SPDX-FileCopyrightText: 2025-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "weathertoolpluginjob.h"
#include "weather_tool_debug.h"
#include <KLocalizedString>
#include <KWeatherCore/LocationQuery>
#include <KWeatherCore/LocationQueryReply>
#include <KWeatherCore/LocationQueryResult>
#include <KWeatherCore/WeatherForecastSource>
#include <QDebug>
using namespace Qt::Literals::StringLiterals;
WeatherToolPluginJob::WeatherToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

WeatherToolPluginJob::~WeatherToolPluginJob() = default;

void WeatherToolPluginJob::start()
{
    qCDebug(WEATHER_TOOL_LOG) << " void WeatherToolPluginJob::start() ";
    if (!canStart()) {
        qCWarning(WEATHER_TOOL_LOG) << " Impossible to start WeatherToolPluginJob" << *this;
        setResult(i18n("Impossible to start job."));
        return;
    }
    Q_EMIT toolInProgress(i18n("Get Current Weather."));
    QString city;
    WeatherToolPluginUtils::WeatherEnum weatherInfo = WeatherToolPluginUtils::WeatherEnum::Unknown;
    const QStringList lst = required();
    for (const auto &arg : lst) {
        for (const auto &resultTool : std::as_const(mToolArguments)) {
            if (resultTool.keyTool == arg) {
                const QString value = resultTool.value;
                if (arg == WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::City)) {
                    city = value;
                    qCDebug(WEATHER_TOOL_LOG) << "City: " << city;
                } else if (arg == WeatherToolPluginUtils::convertPropertyNameEnumToString(WeatherToolPluginUtils::PropertyNameEnum::WeatherInfo)) {
                    weatherInfo = WeatherToolPluginUtils::convertStringToWeatherEnum(value);
                    qCDebug(WEATHER_TOOL_LOG) << "weather info: " << value << " weatherInfo " << weatherInfo;
                }
            }
        }
    }
    if (city.isEmpty() || (weatherInfo == WeatherToolPluginUtils::WeatherEnum::Unknown)) {
        setResult(i18n("No city found."));
        return;
    }
    KWeatherCore::LocationQuery *locationSource = new KWeatherCore::LocationQuery(this);
    auto reply = locationSource->query(city);
    connect(reply, &KWeatherCore::LocationQueryReply::finished, this, [this, reply, weatherInfo]() {
        reply->deleteLater();
        if (reply->error() != KWeatherCore::LocationQueryReply::NoError) {
            qCDebug(WEATHER_TOOL_LOG) << "can't find this place:" << reply->errorMessage();
            setResult(i18n("No location found."));
            return;
        }

        const auto result = reply->result();
        if (!result.empty()) {
            getWeatherFromCity(result.front(), weatherInfo);
        } else {
            setResult(i18n("No location found."));
        }
    });
}

void WeatherToolPluginJob::getWeatherFromCity(const KWeatherCore::LocationQueryResult &city, WeatherToolPluginUtils::WeatherEnum weatherInfo)
{
    auto weatherForecastSource = new KWeatherCore::WeatherForecastSource(this);
    KWeatherCore::PendingWeatherForecast *reply = weatherForecastSource->requestData(city);
    connect(reply, &KWeatherCore::PendingWeatherForecast::finished, this, [this, reply, weatherInfo]() {
        if (reply->error() != KWeatherCore::Reply::NoError) {
            qCWarning(WEATHER_TOOL_LOG) << "Error during getting weather info:" << reply->errorMessage();
            setResult(reply->errorMessage());
            reply->deleteLater();
            return;
        }
        const auto result = reply->value();
        if (result.dailyWeatherForecast().empty()) {
            setResult(i18n("No weather forecast found."));
            reply->deleteLater();
            return;
        }
        const auto dailyWeatherForecast = result.dailyWeatherForecast().front();
        // qDebug() << " result " << dailyWeatherForecast.weatherDescription() << " weatherInfo " << weatherInfo;
        QString resultStr;
        switch (weatherInfo) {
        case WeatherToolPluginUtils::WeatherEnum::Unknown:
            break;
        case WeatherToolPluginUtils::WeatherEnum::Full:
            resultStr = i18n("The weather is %1", dailyWeatherForecast.weatherDescription());
            break;
        case WeatherToolPluginUtils::WeatherEnum::Temperature:
            resultStr = i18n("The temperature will be between %1°C and %2°C.", dailyWeatherForecast.minTemp(), dailyWeatherForecast.maxTemp());
            break;
        case WeatherToolPluginUtils::WeatherEnum::Humidity:
            resultStr = i18n("The humidity is %1", dailyWeatherForecast.humidity());
            break;
        case WeatherToolPluginUtils::WeatherEnum::Pressure:
            resultStr = i18n("The pressure is %1", dailyWeatherForecast.pressure());
            break;
        case WeatherToolPluginUtils::WeatherEnum::UVIndex:
            resultStr = i18n("The uv index is %1", dailyWeatherForecast.uvIndex());
            break;
        }
        setResult(resultStr);
        reply->deleteLater();
    });
}

void WeatherToolPluginJob::setResult(const QString &resultStr)
{
    const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
        .content = resultStr,
        .messageUuid = mMessageUuid,
        .chatId = mChatId,
        .toolIdentifier = mToolIdentifier,
        .attachementInfoList = {},
    };

    Q_EMIT finished(info);
    deleteLater();
}

#include "moc_weathertoolpluginjob.cpp"
