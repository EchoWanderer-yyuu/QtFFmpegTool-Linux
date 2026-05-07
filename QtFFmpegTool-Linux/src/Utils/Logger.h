#pragma once
#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QDateTime>
#include <QMutex>

class Logger : public QObject
{
    Q_OBJECT

public:
    enum class Level { Debug = 0, Info = 1, Warning = 2, Error = 3, Critical = 4 };

    static Logger &instance() {
        static Logger inst;
        return inst;
    }

    void init(const QString &appName, Level level = Level::Info) {
        m_level = level;
        QString logDir = QDir::homePath() + "/.local/share/" + appName + "/logs";
        QDir().mkpath(logDir);
        m_logFile.setFileName(logDir + "/" + QDateTime::currentDateTime().toString("yyyy-MM-dd") + ".log");
        m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
        qInfo() << "Logger initialized, log file:" << m_logFile.fileName();
    }

    void log(Level level, const QString &msg) {
        if (level < m_level) return;
        QString ts = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
        QString levelStr[] = {"[DBG]", "[INF]", "[WRN]", "[ERR]", "[CRT]"};
        QString line = QString("[%1] %2 %3").arg(ts, levelStr[static_cast<int>(level)], msg);
        QMutexLocker lock(&m_mutex);
        if (m_logFile.isOpen()) {
            m_logFile.write((line + "\n").toUtf8());
            m_logFile.flush();
        }
    }

private:
    Logger() = default;
    ~Logger() { if (m_logFile.isOpen()) m_logFile.close(); }
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    QFile m_logFile;
    QMutex m_mutex;
    Level m_level = Level::Info;
};

// Macro shortcuts
#define LOG_D(msg) Logger::instance().log(Logger::Level::Debug, msg)
#define LOG_I(msg) Logger::instance().log(Logger::Level::Info, msg)
#define LOG_W(msg) Logger::instance().log(Logger::Level::Warning, msg)
#define LOG_E(msg) Logger::instance().log(Logger::Level::Error, msg)