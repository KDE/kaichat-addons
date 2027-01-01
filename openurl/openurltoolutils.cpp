/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "openurltoolutils.h"
#include <KApplicationTrader>
#include <KLocalizedString>
#include <KShell>
#include <QDir>
#include <QFileInfo>
#include <QMimeDatabase>
using namespace Qt::Literals::StringLiterals;

namespace
{
// Same lookup as KIO::OpenUrlJob for http(s) urls
KService::Ptr webBrowser()
{
    if (KService::Ptr browser = KApplicationTrader::preferredService(u"x-scheme-handler/https"_s)) {
        return browser;
    }
    return KApplicationTrader::preferredService(u"x-scheme-handler/http"_s);
}
}
QByteArray OpenUrlToolUtils::nameToolId()
{
    return "openurl_tool"_ba;
}

QString OpenUrlToolUtils::propertyUrl()
{
    return u"url"_s;
}

OpenUrlToolUtils::ResolvedUrl OpenUrlToolUtils::resolveUrl(const QString &input)
{
    const QString str = input.trimmed();
    if (str.isEmpty()) {
        return {};
    }
    const QString expanded = KShell::tildeExpand(str);
    // Relative input is refused: resolving it would depend on the files present in the working directory.
    const QUrl url = QDir::isAbsolutePath(expanded) ? QUrl::fromLocalFile(QDir::cleanPath(expanded)) : QUrl(expanded, QUrl::TolerantMode);
    if (!url.isValid()) {
        return {};
    }
    if (const QString scheme = url.scheme(); scheme != "file"_L1 && scheme != "http"_L1 && scheme != "https"_L1) {
        return {};
    }
    if (url.isLocalFile()) {
        if (!url.host().isEmpty() || !QDir::isAbsolutePath(url.toLocalFile())) {
            return {};
        }
        // The file must exist: its mime type is checked here and given to KIO, which won't look at the file again.
        const QString path = url.toLocalFile();
        if (!QFileInfo::exists(path)) {
            return {};
        }
        const QMimeType mimeType = QMimeDatabase().mimeTypeForFile(path);
        // KIO follows a Type=Link desktop file to its target, whatever its scheme.
        if (mimeType.inherits(u"application/x-desktop"_s)) {
            return {};
        }
        // Same types as the binaries and scripts that KIO refuses or opens in another application than the one shown to the user.
        if (mimeType.inherits(u"application/x-executable"_s) || mimeType.inherits(u"application/x-ms-dos-executable"_s)) {
            return {};
        }
        // Same lookup as KIO::OpenUrlJob
        return {.url = url, .mimeType = mimeType.name(), .application = KApplicationTrader::preferredService(mimeType.name())};
    } else if (url.host().isEmpty() || !url.userInfo().isEmpty()) {
        // A user info part ("https://kde.org@evil.example") would mislead the user confirming the call.
        return {};
    }
    // Without a browser KIO downloads the url and opens it in the application of the type chosen by the server.
    KService::Ptr browser = webBrowser();
    if (!browser) {
        return {};
    }
    return {.url = url, .mimeType = {}, .application = browser};
}

QString OpenUrlToolUtils::escapeInvisibleCharacters(const QString &str)
{
    QString result;
    result.reserve(str.size());
    const QList<uint> codePoints = str.toUcs4();
    for (const uint codePoint : codePoints) {
        switch (QChar::category(char32_t(codePoint))) {
        case QChar::Other_Control:
        case QChar::Other_Format:
        case QChar::Separator_Line:
        case QChar::Separator_Paragraph:
        case QChar::Other_PrivateUse:
        case QChar::Other_NotAssigned:
            result += codePoint > 0xffff ? u"\\U%1"_s.arg(codePoint, 8, 16, u'0') : u"\\u%1"_s.arg(codePoint, 4, 16, u'0');
            break;
        default:
            result += QStringView(QChar::fromUcs4(char32_t(codePoint)));
            break;
        }
    }
    return result;
}

QString OpenUrlToolUtils::confirmationDetails(const QString &input)
{
    // The raw input is never shown as is: it could fake lines of this text or hide characters.
    const ResolvedUrl resolved = resolveUrl(input);
    if (resolved.url.isEmpty()) {
        return i18n("This URL will be refused: %1", escapeInvisibleCharacters(input));
    }
    if (!resolved.url.isLocalFile()) {
        // The encoded form shows the ASCII host, so a look-alike domain can't pass for another one.
        const QString details = i18n("URL that will be opened: %1", resolved.url.toString(QUrl::FullyEncoded));
        return details + u'\n' + i18n("Application that will open it: %1", resolved.application->name());
    }
    const QString details = i18n("File that will be opened: %1", escapeInvisibleCharacters(resolved.url.toLocalFile()));
    if (resolved.application) {
        return details + u'\n' + i18n("Application that will open it: %1", resolved.application->name());
    }
    return details + u'\n' + i18n("No application is associated with this file type: you will be asked which one to use.");
}
