/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "fileinfotoolpluginjobtest.h"
#include "../fileinfotoolpluginjob.h"
#include "../fileinfotoolutils.h"
#include <KLocalizedString>
#include <QFile>
#include <QPointer>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
QTEST_GUILESS_MAIN(FileInfoToolPluginJobTest)

using namespace Qt::Literals::StringLiterals;
using ToolArguments = QList<TextAutoGenerateText::TextAutoGenerateReply::ToolCallArgument>;
Q_DECLARE_METATYPE(ToolArguments)

namespace
{
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo runJob(const ToolArguments &arguments)
{
    QPointer<FileInfoToolPluginJob> job = new FileInfoToolPluginJob;
    job->setToolArguments(arguments);
    job->setChatId("chat"_ba);
    job->setMessageUuid("message"_ba);
    job->setToolIdentifier(FileInfoToolUtils::nameToolId());
    job->setRequired({FileInfoToolUtils::propertyPath()});
    QSignalSpy spy(job.data(), &FileInfoToolPluginJob::finished);
    job->start();
    if (spy.count() != 1) {
        return {};
    }
    if (!QTest::qWaitFor([&job]() {
            return job.isNull();
        })) {
        return {};
    }
    return spy.at(0).at(0).value<TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo>();
}
}

FileInfoToolPluginJobTest::FileInfoToolPluginJobTest(QObject *parent)
    : QObject{parent}
{
}

void FileInfoToolPluginJobTest::initTestCase()
{
    KLocalizedString::setLanguages({u"en"_s});
}

void FileInfoToolPluginJobTest::shouldFinishWithoutDescribing_data()
{
    QTest::addColumn<ToolArguments>("arguments");
    QTest::addColumn<QString>("expected");

    const QString noPath = u"No path was given."_s;
    QTest::newRow("no-argument") << ToolArguments{} << noPath;
    QTest::newRow("wrong-key") << ToolArguments{{.keyTool = u"file"_s, .value = u"/tmp"_s}} << noPath;
    QTest::newRow("relative-path") << ToolArguments{{.keyTool = FileInfoToolUtils::propertyPath(), .value = u"report.pdf"_s}}
                                   << u"\"report.pdf\" is not an absolute local path."_s;
    QTest::newRow("http") << ToolArguments{{.keyTool = FileInfoToolUtils::propertyPath(), .value = u"https://kde.org"_s}}
                          << u"\"https://kde.org\" is not an absolute local path."_s;
}

void FileInfoToolPluginJobTest::shouldFinishWithoutDescribing()
{
    // GIVEN
    QFETCH(ToolArguments, arguments);
    QFETCH(QString, expected);

    // WHEN
    const auto info = runJob(arguments);

    // THEN
    QCOMPARE(info.content, expected);
    QCOMPARE(info.chatId, "chat"_ba);
    QCOMPARE(info.messageUuid, "message"_ba);
    QCOMPARE(info.toolIdentifier, FileInfoToolUtils::nameToolId());
}

void FileInfoToolPluginJobTest::shouldDescribeFile()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(u"foo.txt"_s);
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("hello");
    file.close();

    // WHEN
    const auto info = runJob({{.keyTool = FileInfoToolUtils::propertyPath(), .value = path}});

    // THEN
    QCOMPARE(info.content, FileInfoToolUtils::fileInformation(path));
    QCOMPARE(info.chatId, "chat"_ba);
}

#include "moc_fileinfotoolpluginjobtest.cpp"
