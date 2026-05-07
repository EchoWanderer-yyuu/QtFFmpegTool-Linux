#include "FileUtils.h"
#include "Logger.h"
#include <QFileInfo>
#include <QDir>
#include <QLibraryInfo>
#include <QProcess>

QString FileUtils::formatSize(qint64 bytes) {
    const QString units[] = {"B", "KB", "MB", "GB", "TB"};
    int i = 0;
    double sz = bytes;
    while (sz >= 1024 && i < 4) { sz /= 1024; ++i; }
    return QString::number(sz, 'f', 2) + " " + units[i];
}

QString FileUtils::extension(const QString &path) {
    return QFileInfo(path).suffix().toLower();
}

bool FileUtils::ensureDir(const QString &path) {
    QDir d(path);
    if (!d.exists() && !d.mkpath(path)) {
        LOG_E("Failed to create directory: " + path);
        return false;
    }
    return true;
}

QString FileUtils::makeUniquePath(const QString &originalPath, const QString &dir,
                                   const QString &ext) {
    QFileInfo fi(originalPath);
    QString base = fi.baseName();
    QString ts = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return dir + "/" + base + "_" + ts + "." + ext;
}

bool FileUtils::isReadable(const QString &path) {
    QFileInfo fi(path);
    return fi.exists() && fi.isReadable();
}

qint64 FileUtils::getMediaDuration(const QString &path) {
    // Uses ffprobe if available, otherwise returns 0
    QProcess p;
    p.setProgram("ffprobe");
    p.setArguments({"-v", "error", "-show_entries", "format=duration",
                    "-of", "default=noprint_wrappers=1:nokey=1", path});
    p.setProcessChannelMode(QProcess::SeparateChannels);
    p.start();
    if (p.waitForFinished(5000)) {
        bool ok;
        qint64 ms = p.readAllStandardOutput().trimmed().toDouble(&ok) * 1000;
        return ok ? ms : 0;
    }
    return 0;
}

const QStringList &FileUtils::supportedVideoFormats() {
    static QStringList list = {"mp4", "avi", "mkv", "mov", "wmv", "flv", "webm", "m4v", "mpg", "mpeg"};
    return list;
}

const QStringList &FileUtils::supportedAudioFormats() {
    static QStringList list = {"mp3", "wav", "aac", "flac", "ogg", "m4a", "wma", "opus"};
    return list;
}
