/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QDialog>
namespace TextAutoGenerateText
{
class TextAutoGenerateTextToolPlugin;
}
class OpenUrlToolPluginWidget;
class OpenUrlToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit OpenUrlToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~OpenUrlToolPluginDialog() override;

private:
    OpenUrlToolPluginWidget *const mOpenUrlToolPluginWidget;
};
