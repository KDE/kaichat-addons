/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>

class FileInfoToolUtilsTest : public QObject
{
    Q_OBJECT
public:
    explicit FileInfoToolUtilsTest(QObject *parent = nullptr);
    ~FileInfoToolUtilsTest() override = default;

private Q_SLOTS:
    void initTestCase();
    void shouldResolvePath_data();
    void shouldResolvePath();
    void shouldDescribeFile();
    void shouldDescribeFolder();
    void shouldDescribeSymLink();
    void shouldDescribeBrokenSymLink();
    void shouldReportMissingFile();
};
