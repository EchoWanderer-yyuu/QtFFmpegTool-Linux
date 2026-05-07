#pragma once
#include <QObject>
#include <QMap>
#include <QVariant>
#include <functional>

// ── 基类：所有任务类型的公共接口 ──
class BaseTask : public QObject {
    Q_OBJECT
public:
    virtual ~BaseTask() = default;
    virtual QString typeId() const = 0;       // 唯一标识 "video_transcode"
    virtual QString displayName() const = 0; // 显示名 "视频转码"
    // 核心方法：根据参数构建 ffmpeg 参数列表
    virtual QStringList ffmpegArgs(const QString& inputPath,
                                   const QString& outputPath,
                                   const QMap<QString, QVariant>& params) const = 0;
};

// ── 插件化任务注册表（单例） ──
class TaskRegistry {
public:
    static TaskRegistry& instance();

    // 注册新的任务类型（工厂模式）
    void registerTask(const QString& id, std::function<BaseTask*()> factory);

    // 通过 ID 创建任务实例
    BaseTask* create(const QString& id) const;

    // 查询所有已注册的任务类型
    QStringList allTypeIds() const;
    QString displayName(const QString& id) const;

private:
    TaskRegistry() = default;
    QMap<QString, std::function<BaseTask*()>> m_factories;
    QMap<QString, QString> m_names;
};

// ============================================================
//  TODO: 你需要实现的部分
//
//  这是插件化架构的核心：
//
//  1. BaseTask — 任务基类，定义统一接口
//     - typeId(): 返回唯一标识符
//     - displayName(): UI 显示名称
//     - ffmpegArgs(): 根据参数返回 ffmpeg CLI 参数列表
//
//  2. TaskRegistry — 单例注册表（工厂模式 + 策略模式）
//     - registerTask("video_transcode", []{ return new VideoTranscodeTask; })
//     - create("video_transcode") → 返回 VideoTranscodeTask 实例
//     - 支持运行时动态注册新任务类型
//
//  3. 具体任务类 (VideoTranscodeTask, AudioExtractTask, FormatConvertTask)
//     - 继承 BaseTask
//     - 各自实现 ffmpegArgs() 构建不同的参数逻辑
//
//  关键知识点：
//  - 工厂模式: std::function<BaseTask*()> 延迟创建对象
//  - 单例模式: static 局部变量保证线程安全初始化
//  - 策略模式: 不同任务类型有不同的 ffmpegArgs 实现
// ============================================================
