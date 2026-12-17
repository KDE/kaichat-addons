/*
  SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once
#include "textautogeneratetext_version.h"

#include <QVariant>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
class WikipediaToolPlugin : public TextAutoGenerateText::TextAutoGenerateTextToolPlugin
{
    Q_OBJECT
public:
    explicit WikipediaToolPlugin(QObject *parent = nullptr, const QVariantList & = {});
    ~WikipediaToolPlugin() override;

    [[nodiscard]] QString displayName() const override;
    [[nodiscard]] QString description() const override;

    void showConfigureDialog(QWidget *parent) override;

    [[nodiscard]] TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *callTool() override;
    [[nodiscard]] int order() const override;
#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
    [[nodiscard]] TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk risk() const override;
#endif
#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
    [[nodiscard]] TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory toolCategory() const override;
#endif
};
