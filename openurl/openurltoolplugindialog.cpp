/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "openurltoolplugindialog.h"
#include "openurltoolpluginwidget.h"
#include <KLocalizedString>
#include <QBoxLayout>
#include <QDialogButtonBox>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
OpenUrlToolPluginDialog::OpenUrlToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mOpenUrlToolPluginWidget(new OpenUrlToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Open URL Tool Plugin"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mOpenUrlToolPluginWidget->setObjectName(u"mOpenUrlToolPluginWidget"_s);
    mainLayout->addWidget(mOpenUrlToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Close, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::rejected, this, &OpenUrlToolPluginDialog::reject);
}

OpenUrlToolPluginDialog::~OpenUrlToolPluginDialog() = default;

#include "moc_openurltoolplugindialog.cpp"
