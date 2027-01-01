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
class FileInfoToolPluginWidget;
class FileInfoToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FileInfoToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~FileInfoToolPluginDialog() override;

private:
    FileInfoToolPluginWidget *const mFileInfoToolPluginWidget;
};
