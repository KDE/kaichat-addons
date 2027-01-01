/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "openurltoolpluginjobtest.h"
#include "../openurltoolpluginjob.h"
#include "../openurltoolutils.h"
#include <KLocalizedString>
#include <QPointer>
#include <QSignalSpy>
#include <QTest>
QTEST_GUILESS_MAIN(OpenUrlToolPluginJobTest)

using namespace Qt::Literals::StringLiterals;
using ToolArguments = QList<TextAutoGenerateText::TextAutoGenerateReply::ToolCallArgument>;
Q_DECLARE_METATYPE(ToolArguments)

OpenUrlToolPluginJobTest::OpenUrlToolPluginJobTest(QObject *parent)
    : QObject{parent}
{
}

void OpenUrlToolPluginJobTest::initTestCase()
{
    KLocalizedString::setLanguages({u"en"_s});
}

void OpenUrlToolPluginJobTest::shouldFinishWithoutOpening_data()
{
    QTest::addColumn<ToolArguments>("arguments");
    QTest::addColumn<QString>("expected");

    const QString noUrl = u"No URL was given."_s;
    QTest::newRow("no-argument") << ToolArguments{} << noUrl;
    QTest::newRow("wrong-key") << ToolArguments{{.keyTool = u"uri"_s, .value = u"https://kde.org"_s}} << noUrl;
    QTest::newRow("refused-scheme")
        << ToolArguments{{.keyTool = OpenUrlToolUtils::propertyUrl(), .value = u"mailto:foo@kde.org"_s}}
        << u"\"mailto:foo@kde.org\" cannot be opened: only http or https URLs, when a web browser is installed, and absolute paths to existing local files other than programs, scripts and desktop files are accepted."_s;
    QTest::newRow("relative-path")
        << ToolArguments{{.keyTool = OpenUrlToolUtils::propertyUrl(), .value = u"report.pdf"_s}}
        << u"\"report.pdf\" cannot be opened: only http or https URLs, when a web browser is installed, and absolute paths to existing local files other than programs, scripts and desktop files are accepted."_s;
}

void OpenUrlToolPluginJobTest::shouldFinishWithoutOpening()
{
    // GIVEN
    QFETCH(ToolArguments, arguments);
    QFETCH(QString, expected);
    QPointer<OpenUrlToolPluginJob> job = new OpenUrlToolPluginJob;
    job->setToolArguments(arguments);
    job->setChatId("chat"_ba);
    job->setMessageUuid("message"_ba);
    job->setToolIdentifier(OpenUrlToolUtils::nameToolId());
    job->setRequired({OpenUrlToolUtils::propertyUrl()});
    QSignalSpy spy(job.data(), &OpenUrlToolPluginJob::finished);

    // WHEN
    job->start();

    // THEN
    QCOMPARE(spy.count(), 1);
    const auto info = spy.at(0).at(0).value<TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo>();
    QCOMPARE(info.content, expected);
    QCOMPARE(info.chatId, "chat"_ba);
    QCOMPARE(info.messageUuid, "message"_ba);
    QCOMPARE(info.toolIdentifier, OpenUrlToolUtils::nameToolId());
    QTRY_VERIFY(job.isNull());
}

#include "moc_openurltoolpluginjobtest.cpp"
