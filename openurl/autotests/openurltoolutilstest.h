/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>
#include <QTemporaryDir>

class OpenUrlToolUtilsTest : public QObject
{
    Q_OBJECT
public:
    explicit OpenUrlToolUtilsTest(QObject *parent = nullptr);
    ~OpenUrlToolUtilsTest() override = default;

private Q_SLOTS:
    void initTestCase();
    void shouldResolveUrl_data();
    void shouldResolveUrl();
    void shouldRejectExistingDesktopFile();
    void shouldReturnMimeTypeOfLocalFile();
    void shouldShowConfirmationDetails_data();
    void shouldShowConfirmationDetails();

private:
    [[nodiscard]] QString createFile(const QString &name, const QByteArray &content = {}) const;
    QTemporaryDir mDir;
};
