/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "openurltoolutilstest.h"
#include "../openurltoolutils.h"
#include <KLocalizedString>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTest>
QTEST_GUILESS_MAIN(OpenUrlToolUtilsTest)

using namespace Qt::Literals::StringLiterals;
OpenUrlToolUtilsTest::OpenUrlToolUtilsTest(QObject *parent)
    : QObject{parent}
{
}

void OpenUrlToolUtilsTest::initTestCase()
{
    KLocalizedString::setLanguages({u"en"_s});
    QVERIFY(mDir.isValid());

    // Make test applications the default ones for pdf files and web pages, in XDG directories of this test only
    qputenv("XDG_CONFIG_HOME", mDir.filePath(u"xdg-config"_s).toLocal8Bit());
    qputenv("XDG_DATA_HOME", mDir.filePath(u"xdg-data"_s).toLocal8Bit());
    qputenv("XDG_CACHE_HOME", mDir.filePath(u"xdg-cache"_s).toLocal8Bit());
    const QString applicationsDir = QStandardPaths::writableLocation(QStandardPaths::ApplicationsLocation);
    QVERIFY(QDir().mkpath(applicationsDir));
    QFile desktopFile(applicationsDir + u"/kaichat-openurl-test.desktop"_s);
    QVERIFY(desktopFile.open(QIODevice::WriteOnly));
    desktopFile.write("[Desktop Entry]\nType=Application\nName=OpenUrl Test Viewer\nExec=true %f\nMimeType=application/pdf;\n");
    desktopFile.close();
    QFile browserFile(applicationsDir + u"/kaichat-openurl-test-browser.desktop"_s);
    QVERIFY(browserFile.open(QIODevice::WriteOnly));
    browserFile.write("[Desktop Entry]\nType=Application\nName=OpenUrl Test Browser\nExec=true %u\nMimeType=x-scheme-handler/http;x-scheme-handler/https;\n");
    browserFile.close();
    const QString configDir = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    QVERIFY(QDir().mkpath(configDir));
    QFile mimeApps(configDir + u"/mimeapps.list"_s);
    QVERIFY(mimeApps.open(QIODevice::WriteOnly));
    mimeApps.write(
        "[Default Applications]\napplication/pdf=kaichat-openurl-test.desktop;\nx-scheme-handler/https=kaichat-openurl-test-browser.desktop;\n"
        "x-scheme-handler/http=kaichat-openurl-test-browser.desktop;\n");
    mimeApps.close();
}

QString OpenUrlToolUtilsTest::createFile(const QString &name, const QByteArray &content) const
{
    const QString path = mDir.filePath(name);
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(content);
    }
    return path;
}

void OpenUrlToolUtilsTest::shouldResolveUrl_data()
{
    QTest::addColumn<QString>("input");
    QTest::addColumn<QUrl>("expected");

    QTest::newRow("empty") << QString() << QUrl();
    QTest::newRow("spaces") << u"   "_s << QUrl();
    QTest::newRow("https") << u"https://kde.org"_s << QUrl(u"https://kde.org"_s);
    QTest::newRow("http-trimmed") << u"  http://kde.org/a  "_s << QUrl(u"http://kde.org/a"_s);
    QTest::newRow("uppercase-scheme") << u"HTTPS://kde.org"_s << QUrl(u"https://kde.org"_s);
    QTest::newRow("no-host") << u"https:"_s << QUrl();
    QTest::newRow("bare-host") << u"www.kde.org"_s << QUrl();
    QTest::newRow("relative-file") << u"report.pdf"_s << QUrl();
    QTest::newRow("relative-path") << u"Documents/a.pdf"_s << QUrl();
    QTest::newRow("unknown-user-tilde") << u"~nosuchuserkaichat/a.pdf"_s << QUrl();
    QTest::newRow("file-relative") << u"file:report.pdf"_s << QUrl();
    QTest::newRow("file-empty") << u"file:"_s << QUrl();
    QTest::newRow("file-host") << u"file://host/x.pdf"_s << QUrl();
    QTest::newRow("user-info") << u"https://kde.org@evil.example/"_s << QUrl();
    QTest::newRow("user-password") << u"https://user:pw@kde.org"_s << QUrl();
    QTest::newRow("unencoded-space") << u"https://kde.org/path with space"_s << QUrl(u"https://kde.org/path%20with%20space"_s);
    const QString pdf = createFile(u"a.pdf"_s);
    QTest::newRow("desktop-file") << createFile(u"foo.desktop"_s) << QUrl();
    QTest::newRow("absolute-path") << pdf << QUrl::fromLocalFile(pdf);
    QTest::newRow("not-clean-path") << mDir.path() + u"/../"_s + QFileInfo(mDir.path()).fileName() + u"/a.pdf"_s << QUrl::fromLocalFile(pdf);
    QTest::newRow("script") << createFile(u"a.sh"_s, "#!/bin/sh\necho\n") << QUrl();
    QTest::newRow("windows-program") << createFile(u"a.exe"_s, "MZ\x90") << QUrl();
    QTest::newRow("program") << QCoreApplication::applicationFilePath() << QUrl();
    QTest::newRow("missing-file") << mDir.filePath(u"missing.pdf"_s) << QUrl();
    QTest::newRow("file-url") << QUrl::fromLocalFile(pdf).toString() << QUrl::fromLocalFile(pdf);
    QTest::newRow("tilde") << u"~"_s << QUrl::fromLocalFile(QDir::homePath());
    QTest::newRow("mailto") << u"mailto:foo@kde.org"_s << QUrl();
    QTest::newRow("javascript") << u"javascript:alert(1)"_s << QUrl();
    QTest::newRow("ftp") << u"ftp://kde.org"_s << QUrl();
    QTest::newRow("smb") << u"smb://server/share"_s << QUrl();
}

void OpenUrlToolUtilsTest::shouldResolveUrl()
{
    // GIVEN
    QFETCH(QString, input);
    QFETCH(QUrl, expected);

    // WHEN
    const QUrl url = OpenUrlToolUtils::resolveUrl(input).url;

    // THEN
    QCOMPARE(url, expected);
}

void OpenUrlToolUtilsTest::shouldRejectExistingDesktopFile()
{
    // Given a link desktop file named without the .desktop extension
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(u"link"_s);
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("[Desktop Entry]\nType=Link\nURL=smb://server/share\n");
    file.close();

    // WHEN
    const QUrl url = OpenUrlToolUtils::resolveUrl(path).url;

    // THEN
    QCOMPARE(url, QUrl());
}

void OpenUrlToolUtilsTest::shouldReturnMimeTypeOfLocalFile()
{
    // Given a pdf file named without extension, and a remote url
    const QString path = createFile(u"document"_s, "%PDF-1.4\n");

    // WHEN
    const OpenUrlToolUtils::ResolvedUrl local = OpenUrlToolUtils::resolveUrl(path);
    const OpenUrlToolUtils::ResolvedUrl remote = OpenUrlToolUtils::resolveUrl(u"https://kde.org"_s);

    // THEN
    QCOMPARE(local.mimeType, u"application/pdf"_s);
    QVERIFY(remote.mimeType.isEmpty());
}

void OpenUrlToolUtilsTest::shouldShowConfirmationDetails_data()
{
    QTest::addColumn<QString>("input");
    QTest::addColumn<QString>("expected");

    QTest::newRow("remote") << u" https://kde.org/ "_s << u"URL that will be opened: https://kde.org/\nApplication that will open it: OpenUrl Test Browser"_s;
    QTest::newRow("look-alike-host") << u"https://kd\u0435.org/"_s
                                     << u"URL that will be opened: https://xn--kd-olc.org/\nApplication that will open it: OpenUrl Test Browser"_s;
    QTest::newRow("fake-line")
        << u"https://evil.example/\nURL that will be opened: https://kde.org/"_s
        << u"URL that will be opened: https://evil.example/%0AURL%20that%20will%20be%20opened:%20https://kde.org/\nApplication that will open it: OpenUrl Test Browser"_s;
    QTest::newRow("right-to-left-override")
        << u"https://kde.org/\u202Efdp.exe"_s
        << u"URL that will be opened: https://kde.org/%E2%80%AEfdp.exe\nApplication that will open it: OpenUrl Test Browser"_s;
    const QString path = createFile(u"a b.pdf"_s);
    QTest::newRow("local-file") << path << u"File that will be opened: %1\nApplication that will open it: OpenUrl Test Viewer"_s.arg(path);
    QTest::newRow("refused") << u"mailto:foo@kde.org"_s << u"This URL will be refused: mailto:foo@kde.org"_s;
    QTest::newRow("refused-fake-line") << u"mailto:a\nURL that will be opened: https://kde.org/"_s
                                       << u"This URL will be refused: mailto:a\\u000aURL that will be opened: https://kde.org/"_s;
    QTest::newRow("refused-tag-character") << u"mailto:a"_s + QString::fromUcs4(U"\U000E0041", 1) << u"This URL will be refused: mailto:a\\U000e0041"_s;
    QTest::newRow("refused-private-use") << u"mailto:\uE000"_s << u"This URL will be refused: mailto:\\ue000"_s;
    QTest::newRow("refused-right-to-left-override") << u"mailto:\u202Eexe"_s << u"This URL will be refused: mailto:\\u202eexe"_s;
}

void OpenUrlToolUtilsTest::shouldShowConfirmationDetails()
{
    // GIVEN
    QFETCH(QString, input);
    QFETCH(QString, expected);

    // WHEN
    const QString details = OpenUrlToolUtils::confirmationDetails(input);

    // THEN
    QCOMPARE(details, expected);
}

#include "moc_openurltoolutilstest.cpp"
