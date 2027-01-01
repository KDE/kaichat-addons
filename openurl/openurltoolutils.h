/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <KService>
#include <QByteArray>
#include <QString>
#include <QUrl>

namespace OpenUrlToolUtils
{
[[nodiscard]] QByteArray nameToolId();
[[nodiscard]] QString propertyUrl();
struct ResolvedUrl {
    QUrl url;
    // Empty for a remote url
    QString mimeType;
    // The application KIO will use: the web browser or the default application of the file type, if any
    KService::Ptr application;
};
/*!
 * Converts the tool argument, an http(s) or file url or an absolute local path, into the url to open.
 * Returns an empty url when the tool must not open it.
 */
[[nodiscard]] ResolvedUrl resolveUrl(const QString &input);
/*!
 * Returns the text shown to the user before opening \a input: the exact url or file that will be opened
 * and the application that will open it.
 */
[[nodiscard]] QString confirmationDetails(const QString &input);
/*!
 * Returns \a str with invisible or unassigned characters replaced by their code point, as "\\uXXXX" or "\\UXXXXXXXX".
 */
[[nodiscard]] QString escapeInvisibleCharacters(const QString &str);
}
