#pragma once
#include <QObject>
#include <QRunnable>
#include <QProcess>
#include <QMap>
#include <QVariant>
#include <QAtomicInt>
#include "Core/TaskModel.h"

class TaskWorker : public QObject, public QRunnable
{
    Q_OBJECT

public:
    struct Config {
        QString taskId;
        QString inputPath;
        QString outputPath;
        QMap<QString, QVariant> params;
        int maxConcurrent = 1;
    };

    explicit TaskWorker(const Config &config, QObject *parent = nullptr);
    ~TaskWorker();

    // QRunnable 接口 — 在线程池中执行
    void run() override;

    // 取消当前任务
    void cancel();

signals:
    void progressUpdated(const QString &taskId, int percent);   // 进度更新 0-99
    void statusUpdated(const QString &taskId, TaskModel::Status status, const QString &msg);
    void completed(const QString &taskId, bool success, const QString &msg);

private:
    Config m_cfg;
    QProcess *m_proc = nullptr;
    QAtomicInt m_cancelled{0};

    // 解析 FFmpeg 输出的进度信息
    void parseProgress(const QString &line);
};

// ============================================================
//  TODO: 你需要实现的部分
//
//  TaskWorker 是多任务并发的核心：
//  - 继承 QRunnable → 可放入 QThreadPool 并发执行
//  - 继承 QObject   → 能发信号通知 UI 更新
//
//  run() 方法需要：
//  1. 用 FFmpegProcessor::buildArgs() 构建 ffmpeg 命令行参数
//  2. 启动 QProcess 执行 ffmpeg
//  3. 解析 stderr 输出获取进度 (parseProgress)
//  4. 监听 finished 信号判断成功/失败
//  5. 通过信号通知 MainWindow 更新 UI
//
//  关键知识点：
//  - setAutoDelete(false) — 禁止 QRunnable 自动删除（我们自己管理生命周期）
//  - QProcess + ffmpeg 的进度解析（out_time_ms / duration 正则）
//  - QAtomicInt 实现线程安全的取消标志
// ============================================================
