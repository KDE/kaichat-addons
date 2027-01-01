/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPluginJob>
class OpenUrlToolPluginJob : public TextAutoGenerateText::TextAutoGenerateTextToolPluginJob
{
    Q_OBJECT
public:
    explicit OpenUrlToolPluginJob(QObject *parent = nullptr);
    ~OpenUrlToolPluginJob() override;

    void start() override;

private:
    void sendResult(const QString &content);
};
