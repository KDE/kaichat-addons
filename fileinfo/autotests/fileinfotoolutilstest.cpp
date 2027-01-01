/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "fileinfotoolutilstest.h"
#include "../fileinfotoolutils.h"
#include <KFormat>
#include <KLocalizedString>
#include <QDir>
#include <QFile>
#include <QMimeDatabase>
#include <QTemporaryDir>
#include <QTest>
QTEST_GUILESS_MAIN(FileInfoToolUtilsTest)

using namespace Qt::Literals::StringLiterals;

FileInfoToolUtilsTest::FileInfoToolUtilsTest(QObject *parent)
    : QObject{parent}
{
}

void FileInfoToolUtilsTest::initTestCase()
{
    KLocalizedString::setLanguages({u"en"_s});
}

void FileInfoToolUtilsTest::shouldResolvePath_data()
{
    QTest::addColumn<QString>("input");
    QTest::addColumn<QString>("expected");

    QTest::newRow("empty") << QString() << QString();
    QTest::newRow("spaces") << u"  "_s << QString();
    QTest::newRow("absolute") << u"/tmp/foo.txt"_s << u"/tmp/foo.txt"_s;
    QTest::newRow("trimmed") << u" /tmp/foo.txt\n"_s << u"/tmp/foo.txt"_s;
    QTest::newRow("cleaned") << u"/tmp//bar/../foo.txt"_s << u"/tmp/foo.txt"_s;
    QTest::newRow("tilde") << u"~/foo.txt"_s << QDir::homePath() + u"/foo.txt"_s;
    QTest::newRow("file-url") << u"file:///tmp/foo%20bar.txt"_s << u"/tmp/foo bar.txt"_s;
    QTest::newRow("file-url-with-host") << u"file://host/tmp/foo.txt"_s << QString();
    QTest::newRow("relative") << u"foo.txt"_s << QString();
    QTest::newRow("http") << u"https://kde.org/foo.txt"_s << QString();
}

void FileInfoToolUtilsTest::shouldResolvePath()
{
    // GIVEN
    QFETCH(QString, input);
    QFETCH(QString, expected);

    // WHEN
    const QString path = FileInfoToolUtils::resolvePath(input);

    // THEN
    QCOMPARE(path, expected);
}

void FileInfoToolUtilsTest::shouldDescribeFile()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(u"foo.txt"_s);
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("hello");
    file.close();
    QVERIFY(file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ReadGroup));

    // WHEN
    const QStringList lines = FileInfoToolUtils::fileInformation(path).split(u'\n');

    // THEN
    QCOMPARE(lines.at(0), u"Path: %1"_s.arg(path));
    QVERIFY(lines.contains(u"Kind: regular file"_s));
    QVERIFY(lines.contains(u"Size: 5 bytes (%1)"_s.arg(KFormat().formatByteSize(5))));
    QVERIFY(lines.contains(u"MIME type: text/plain (%1)"_s.arg(QMimeDatabase().mimeTypeForName(u"text/plain"_s).comment())));
    QVERIFY(lines.contains(u"Permissions: rw-r-----"_s));
    QVERIFY(lines.contains(u"Readable by the current user: yes"_s));
    QVERIFY(lines.contains(u"Executable by the current user: no"_s));
    QVERIFY(lines.contains(u"Hidden: no"_s));
    QVERIFY(std::any_of(lines.cbegin(), lines.cend(), [](const QString &line) {
        return line.startsWith(u"Last modified: "_s) && line != u"Last modified: unknown"_s;
    }));
}

void FileInfoToolUtilsTest::shouldDescribeFolder()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QVERIFY(QDir(dir.path()).mkdir(u"sub"_s));
    QFile file(dir.filePath(u".hidden"_s));
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.close();

    // WHEN
    const QStringList lines = FileInfoToolUtils::fileInformation(dir.path()).split(u'\n');

    // THEN
    QVERIFY(lines.contains(u"Kind: folder"_s));
    QVERIFY(lines.contains(u"Number of entries: 2"_s));
    QVERIFY(lines.contains(u"MIME type: inode/directory (%1)"_s.arg(QMimeDatabase().mimeTypeForName(u"inode/directory"_s).comment())));
    QVERIFY(!std::any_of(lines.cbegin(), lines.cend(), [](const QString &line) {
        return line.startsWith(u"Size: "_s);
    }));
}

void FileInfoToolUtilsTest::shouldDescribeSymLink()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString target = dir.filePath(u"target.txt"_s);
    QFile file(target);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("abc");
    file.close();
    const QString link = dir.filePath(u"link"_s);
    QVERIFY(QFile::link(target, link));

    // WHEN
    const QStringList lines = FileInfoToolUtils::fileInformation(link).split(u'\n');

    // THEN
    QCOMPARE(lines.at(0), u"Path: %1"_s.arg(link));
    QCOMPARE(lines.at(1), u"Type: symbolic link to %1"_s.arg(target));
    QVERIFY(lines.contains(u"Kind: regular file"_s));
    QVERIFY(lines.contains(u"Size: 3 bytes (%1)"_s.arg(KFormat().formatByteSize(3))));
}

void FileInfoToolUtilsTest::shouldDescribeBrokenSymLink()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString target = dir.filePath(u"missing.txt"_s);
    const QString link = dir.filePath(u"link"_s);
    QVERIFY(QFile::link(target, link));

    // WHEN
    const QString info = FileInfoToolUtils::fileInformation(link);

    // THEN
    QCOMPARE(info, u"Path: %1\nType: symbolic link to %2\nThe target of the link does not exist."_s.arg(link, target));
}

void FileInfoToolUtilsTest::shouldReportMissingFile()
{
    // GIVEN
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(u"missing.txt"_s);

    // WHEN
    const QString info = FileInfoToolUtils::fileInformation(path);

    // THEN
    QCOMPARE(info, u"\"%1\" does not exist."_s.arg(path));
}

#include "moc_fileinfotoolutilstest.cpp"
