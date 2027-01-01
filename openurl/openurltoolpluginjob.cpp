/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "openurltoolpluginjob.h"
#include "openurl_tool_debug.h"
#include "openurltoolutils.h"

#include <KIO/JobUiDelegateFactory>
#include <KIO/OpenUrlJob>
#include <KLocalizedString>
#include <KSandbox>
#include <QUrl>

OpenUrlToolPluginJob::OpenUrlToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

OpenUrlToolPluginJob::~OpenUrlToolPluginJob() = default;

void OpenUrlToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(OPENURL_TOOL_LOG) << " Impossible to start OpenUrlToolPluginJob" << *this;
        sendResult(i18n("No URL was given."));
        return;
    }

    // In a sandbox KIO goes through the portal, which skips every check done here.
    if (KSandbox::isInside()) {
        sendResult(i18n("URLs cannot be opened from a sandboxed application."));
        return;
    }

    Q_EMIT toolInProgress(i18n("Opening URL…"));
    QString urlStr;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == OpenUrlToolUtils::propertyUrl()) {
            urlStr = resultTool.value;
            qCDebug(OPENURL_TOOL_LOG) << "url: " << urlStr;
            break;
        }
    }

    const OpenUrlToolUtils::ResolvedUrl resolved = OpenUrlToolUtils::resolveUrl(urlStr);
    const QUrl url = resolved.url;
    if (url.isEmpty()) {
        qCWarning(OPENURL_TOOL_LOG) << "Invalid or unsupported url" << urlStr;
        sendResult(
            i18n("\"%1\" cannot be opened: only http or https URLs, when a web browser is installed, and absolute paths to existing local files other than "
                 "programs, scripts and desktop files "
                 "are accepted.",
                 urlStr));
        return;
    }

    auto job = resolved.mimeType.isEmpty() ? new KIO::OpenUrlJob(url) : new KIO::OpenUrlJob(url, resolved.mimeType);
    job->setUiDelegate(KIO::createDefaultJobUiDelegate(KJobUiDelegate::AutoHandlingDisabled, nullptr));
    // Binaries are refused and scripts are opened in their default application instead of being run.
    job->setRunExecutables(false);
    connect(job, &KJob::result, this, [this, url](KJob *kjob) {
        if (kjob->error()) {
            qCWarning(OPENURL_TOOL_LOG) << "Impossible to open" << url << kjob->errorString();
            sendResult(i18n("Impossible to open \"%1\": %2", url.toDisplayString(), kjob->errorString()));
        } else {
            sendResult(i18n("\"%1\" was opened with the default application.", url.toDisplayString()));
        }
    });
    job->start();
}

void OpenUrlToolPluginJob::sendResult(const QString &content)
{
    const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
        .content = content,
        .messageUuid = mMessageUuid,
        .chatId = mChatId,
        .toolIdentifier = mToolIdentifier,
        .attachementInfoList = {},
    };
    Q_EMIT finished(info);
    deleteLater();
}

#include "moc_openurltoolpluginjob.cpp"
