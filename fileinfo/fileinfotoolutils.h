/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QByteArray>
#include <QString>

namespace FileInfoToolUtils
{
[[nodiscard]] QByteArray nameToolId();
[[nodiscard]] QString propertyPath();
/*!
 * Converts the tool argument, an absolute local path ('~' allowed) or a file url, into a clean absolute path.
 * Returns an empty string when the argument is not an absolute local path.
 */
[[nodiscard]] QString resolvePath(const QString &input);
/*!
 * Returns a description of the file or folder at the absolute \a path: type, size, mime type, permissions,
 * owner and dates, one "name: value" line each, or a message saying it doesn't exist.
 */
[[nodiscard]] QString fileInformation(const QString &path);
}
