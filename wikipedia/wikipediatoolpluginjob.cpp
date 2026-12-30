/*
  SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "wikipediatoolpluginjob.h"
#include "wikipedia_tool_debug.h"
#include "wikipediatoolutils.h"

#include <KIO/Job>
#include <KIO/TransferJob>

using namespace Qt::Literals::StringLiterals;
WikipediaToolPluginJob::WikipediaToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

WikipediaToolPluginJob::~WikipediaToolPluginJob() = default;

void WikipediaToolPluginJob::start()
{
    qDebug() << " void WikipediaToolPluginJob::start() ";
    if (!canStart()) {
        qWarning() << " Impossible to start WikipediaToolPluginJob" << *this;
        deleteLater();
        return;
    }

    Q_EMIT toolInProgress(i18n("Get Wikipedia Page."));
    QString title;
    const QStringList lst = required();
    for (const auto &arg : lst) {
        for (const auto &resultTool : std::as_const(mToolArguments)) {
            if (resultTool.keyTool == arg) {
                const QString value = resultTool.value;
                if (arg == WikipediaToolUtils::propertyTitle()) {
                    title = value;
                    qCDebug(WIKIPEDIA_TOOL_LOG) << "title: " << title;
                }
            }
        }
    }

    if (title.isEmpty()) {
        const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
            .content = i18n("No title found"),
            .messageUuid = mMessageUuid,
            .chatId = mChatId,
            .toolIdentifier = mToolIdentifier,
            .attachementInfoList = {},
        };
        Q_EMIT finished(info);
        deleteLater();
        return;
    }
    downloadWikipediaContent(title);
}

void WikipediaToolPluginJob::downloadWikipediaContent(const QString &title)
{
    const QUrl url = QUrl(QStringLiteral("https://api.wikimedia.org/core/v1/wikipedia/en/search/title?q=%1&limit=1").arg(title));
    auto job = KIO::get(url, KIO::NoReload, KIO::HideProgressInfo);
    connect(job, &KIO::TransferJob::data, this, [this](KIO::Job *job, const QByteArray &data) {
        mData += data;
        qDebug() << " data " << data;
    });
    connect(job, &KIO::TransferJob::result, this, [this](KJob *job) {
        if (job->error()) {
            qDebug() << "Error:" << job->errorString();
            Q_EMIT finished({});
            deleteLater();
        } else {
            qDebug() << "Download completed successfully!";
            const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
                .content = QString::fromUtf8(mData),
                .messageUuid = mMessageUuid,
                .chatId = mChatId,
                .toolIdentifier = mToolIdentifier,
                .attachementInfoList = {},
            };
            Q_EMIT finished(info);
            deleteLater();
        }
    });
}

#include "moc_wikipediatoolpluginjob.cpp"
