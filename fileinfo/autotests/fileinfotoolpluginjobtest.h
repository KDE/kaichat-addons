/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>

class FileInfoToolPluginJobTest : public QObject
{
    Q_OBJECT
public:
    explicit FileInfoToolPluginJobTest(QObject *parent = nullptr);
    ~FileInfoToolPluginJobTest() override = default;

private Q_SLOTS:
    void initTestCase();
    void shouldFinishWithoutDescribing_data();
    void shouldFinishWithoutDescribing();
    void shouldDescribeFile();
};
