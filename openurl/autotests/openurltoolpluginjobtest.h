/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QObject>

class OpenUrlToolPluginJobTest : public QObject
{
    Q_OBJECT
public:
    explicit OpenUrlToolPluginJobTest(QObject *parent = nullptr);
    ~OpenUrlToolPluginJobTest() override = default;

private Q_SLOTS:
    void initTestCase();
    void shouldFinishWithoutOpening_data();
    void shouldFinishWithoutOpening();
};
