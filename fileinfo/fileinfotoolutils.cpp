/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "fileinfotoolutils.h"
#include <KFormat>
#include <KLocalizedString>
#include <KShell>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QMimeDatabase>
#include <QUrl>
using namespace Qt::Literals::StringLiterals;

namespace
{
QString yesNo(bool value)
{
    return value ? i18n("yes") : i18n("no");
}

QString permissionsString(QFileDevice::Permissions permissions)
{
    QString str;
    str += permissions & QFileDevice::ReadOwner ? u'r' : u'-';
    str += permissions & QFileDevice::WriteOwner ? u'w' : u'-';
    str += permissions & QFileDevice::ExeOwner ? u'x' : u'-';
    str += permissions & QFileDevice::ReadGroup ? u'r' : u'-';
    str += permissions & QFileDevice::WriteGroup ? u'w' : u'-';
    str += permissions & QFileDevice::ExeGroup ? u'x' : u'-';
    str += permissions & QFileDevice::ReadOther ? u'r' : u'-';
    str += permissions & QFileDevice::WriteOther ? u'w' : u'-';
    str += permissions & QFileDevice::ExeOther ? u'x' : u'-';
    return str;
}

QString dateString(const QDateTime &dateTime)
{
    // ISO 8601 with the UTC offset can't be misread by the model, unlike a localized date.
    return dateTime.isValid() ? dateTime.toOffsetFromUtc(dateTime.offsetFromUtc()).toString(Qt::ISODate) : i18n("unknown");
}
}

QByteArray FileInfoToolUtils::nameToolId()
{
    return "fileinfo_tool"_ba;
}

QString FileInfoToolUtils::propertyPath()
{
    return u"path"_s;
}

QString FileInfoToolUtils::resolvePath(const QString &input)
{
    const QString str = input.trimmed();
    if (str.isEmpty()) {
        return {};
    }
    QString path;
    if (str.startsWith("file:"_L1)) {
        const QUrl url(str);
        if (!url.isValid() || !url.isLocalFile() || !url.host().isEmpty()) {
            return {};
        }
        path = url.toLocalFile();
    } else {
        path = KShell::tildeExpand(str);
    }
    // Relative input is refused: resolving it would depend on the working directory.
    if (!QDir::isAbsolutePath(path)) {
        return {};
    }
    return QDir::cleanPath(path);
}

QString FileInfoToolUtils::fileInformation(const QString &path)
{
    const QFileInfo info(path);
    // exists() follows symbolic links: a broken link is still described.
    if (!info.exists() && !info.isSymLink()) {
        return i18n("\"%1\" does not exist.", path);
    }

    QStringList lines;
    lines << i18n("Path: %1", path);
    if (info.isSymLink()) {
        lines << i18n("Type: symbolic link to %1", info.symLinkTarget());
        if (!info.exists()) {
            lines << i18n("The target of the link does not exist.");
            return lines.join(u'\n');
        }
    }
    // The other values are those of the link's target.
    if (info.isDir()) {
        lines << i18n("Kind: folder");
        const qsizetype count = QDir(path).entryList(QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot).count();
        lines << i18n("Number of entries: %1", count);
    } else {
        lines << (info.isFile() ? i18n("Kind: regular file") : i18n("Kind: special file"));
        lines << i18n("Size: %1 bytes (%2)", info.size(), KFormat().formatByteSize(info.size()));
    }
    const QMimeType mimeType = QMimeDatabase().mimeTypeForFile(info);
    lines << i18n("MIME type: %1 (%2)", mimeType.name(), mimeType.comment());
    lines << i18n("Permissions: %1", permissionsString(info.permissions()));
    lines << i18n("Owner: %1", info.owner().isEmpty() ? QString::number(info.ownerId()) : info.owner());
    lines << i18n("Group: %1", info.group().isEmpty() ? QString::number(info.groupId()) : info.group());
    lines << i18n("Readable by the current user: %1", yesNo(info.isReadable()));
    lines << i18n("Writable by the current user: %1", yesNo(info.isWritable()));
    lines << i18n("Executable by the current user: %1", yesNo(info.isExecutable()));
    lines << i18n("Hidden: %1", yesNo(info.isHidden()));
    lines << i18n("Created: %1", dateString(info.birthTime()));
    lines << i18n("Last modified: %1", dateString(info.lastModified()));
    lines << i18n("Last read: %1", dateString(info.lastRead()));
    return lines.join(u'\n');
}
