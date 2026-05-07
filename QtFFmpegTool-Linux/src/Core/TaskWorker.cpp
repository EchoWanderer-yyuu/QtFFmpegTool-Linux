#include "TaskWorker.h"
#include "FFmpeg/FFmpegProcessor.h"
#include "Utils/Logger.h"
#include <QFile>

// ============================================================
//  TODO: TaskWorker 实现
//
//  这是多任务并发处理的核心类。
//  每个 TaskWorker 对应一个 FFmpeg 转码任务，
//  通过 QThreadPool 在独立线程中运行。
// ============================================================

TaskWorker::TaskWorker(const Config &config, QObject *parent)
    : QObject(parent), m_cfg(config)
{
    // TODO: 关键！禁止 QRunnable 自动 delete
    // QThreadPool 默认会在 run() 结束后删除 runnable
    // 但我们需要在 run() 中用信号槽异步等待 ffmpeg 完成
    // 所以必须禁用自动删除，自己管理生命周期
    // setAutoDelete(false);
}

TaskWorker::~TaskWorker()
{
    // TODO: 清理资源（如果有）
}

void TaskWorker::run()
{
    // ========================================================
    //  TODO: 核心方法 — 执行 FFmpeg 任务
    //
    //  步骤：
    //  1. emit statusUpdated(Running, "启动中...")
    //  2. 调用 FFmpegProcessor::buildArgs() 构建命令行参数
    //  3. 创建 QProcess，设置程序为 "ffmpeg"，参数为 buildArgs 的结果
    //  4. 连接 readyReadStandardError → parseProgress（解析进度）
    //  5. 连接 finished → 判断成功/失败，emit completed
    //  6. 启动进程 m_proc->start()
    //  7. 等待进程结束（用事件循环或 waitForFinished）
    //
    //  注意：
    //  - ffmpeg 进度写在 stderr，不是 stdout！
    //  - 进度格式: out_time_ms=123456789 或 time=00:01:23.45
    //  - 需要解析总时长和当前时间来计算百分比
    //  - 取消时调用 m_proc->kill()
    // ========================================================

    LOG_I(QString("Task [%1] starting...").arg(m_cfg.taskId));
}

void TaskWorker::parseProgress(const QString &line)
{
    // TODO: 解析 FFmpeg 输出的进度行
    //
    // FFmpeg stderr 输出示例：
    //   duration=00:05:30.00
    //   out_time_ms=1234567
    //   progress=continue (或 end)
    //
    // 解析策略：
    // 1. 用正则提取 out_time_ms 的值
    // 2. 用正则提取 duration 的值（只提取一次作为总时长）
    // 3. percent = (当前时间 / 总时长) * 100
    // 4. emit progressUpdated(taskId, percent) 通知 UI 更新进度条
    //
    // 提示：使用 QRegularExpression，如：
    //   QRegularExpression reMs(R"(out_time_ms=(\d+))");
    //   QRegularExpression reDur(R"(duration=(\d+):(\d+):(\d+))");
}

void TaskWorker::cancel()
{
    // TODO: 设置取消标志 + 终止 ffmpeg 进程
    // 1. m_cancelled.storeRelaxed(1);
    // 2. if (m_proc && m_proc->state() != NotRunning) m_proc->kill();
}
