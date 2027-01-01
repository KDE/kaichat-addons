/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPluginJob>
class FileInfoToolPluginJob : public TextAutoGenerateText::TextAutoGenerateTextToolPluginJob
{
    Q_OBJECT
public:
    explicit FileInfoToolPluginJob(QObject *parent = nullptr);
    ~FileInfoToolPluginJob() override;

    void start() override;

private:
    void sendResult(const QString &content);
};
