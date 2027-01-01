/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "fileinfotoolplugindialog.h"
#include "fileinfotoolpluginwidget.h"
#include <KLocalizedString>
#include <QBoxLayout>
#include <QDialogButtonBox>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
FileInfoToolPluginDialog::FileInfoToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mFileInfoToolPluginWidget(new FileInfoToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure File Info Tool Plugin"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mFileInfoToolPluginWidget->setObjectName(u"mFileInfoToolPluginWidget"_s);
    mainLayout->addWidget(mFileInfoToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Close, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::rejected, this, &FileInfoToolPluginDialog::reject);
}

FileInfoToolPluginDialog::~FileInfoToolPluginDialog() = default;

#include "moc_fileinfotoolplugindialog.cpp"
