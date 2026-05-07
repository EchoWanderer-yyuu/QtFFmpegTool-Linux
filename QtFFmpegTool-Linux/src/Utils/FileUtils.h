#pragma once
#include <QString>
#include <QStringList>

namespace FileUtils {

/** Human-readable file size string */
QString formatSize(qint64 bytes);

/** Get file extension in lower case */
QString extension(const QString &path);

/** Ensure output dir exists, return false on error */
bool ensureDir(const QString &path);

/** Generate a unique output path: dir/name_timestamp.ext */
QString makeUniquePath(const QString &originalPath, const QString &dir, const QString &ext);

/** Check if file exists and is readable */
bool isReadable(const QString &path);

/** Get duration of media file in seconds using FFmpeg */
qint64 getMediaDuration(const QString &path);

/** Supported format lists */
const QStringList &supportedVideoFormats();
const QStringList &supportedAudioFormats();

} // namespace FileUtils