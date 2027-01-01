/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "fileinfotoolpluginjob.h"
#include "fileinfo_tool_debug.h"
#include "fileinfotoolutils.h"

#include <KLocalizedString>

FileInfoToolPluginJob::FileInfoToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

FileInfoToolPluginJob::~FileInfoToolPluginJob() = default;

void FileInfoToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(FILEINFO_TOOL_LOG) << " Impossible to start FileInfoToolPluginJob" << *this;
        sendResult(i18n("No path was given."));
        return;
    }

    QString pathStr;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == FileInfoToolUtils::propertyPath()) {
            pathStr = resultTool.value;
            qCDebug(FILEINFO_TOOL_LOG) << "path: " << pathStr;
            break;
        }
    }

    const QString path = FileInfoToolUtils::resolvePath(pathStr);
    if (path.isEmpty()) {
        qCWarning(FILEINFO_TOOL_LOG) << "Invalid path" << pathStr;
        sendResult(i18n("\"%1\" is not an absolute local path.", pathStr));
        return;
    }
    sendResult(FileInfoToolUtils::fileInformation(path));
}

void FileInfoToolPluginJob::sendResult(const QString &content)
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

#include "moc_fileinfotoolpluginjob.cpp"
