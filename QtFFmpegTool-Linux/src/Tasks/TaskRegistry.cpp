#include "TaskRegistry.h"
#include "VideoTranscodeTask.h"
#include "AudioExtractTask.h"
#include "FormatConvertTask.h"

// ============================================================
//  TODO: TaskRegistry 实现
//
//  插件化任务注册表 — 工厂模式 + 单例模式
// ============================================================

TaskRegistry& TaskRegistry::instance()
{
    // TODO: 实现单例（ Meyers' Singleton，C++11 保证线程安全）
    // static TaskRegistry reg;
    //
    // TODO: 注册内置任务类型（只执行一次）
    // 用 static bool + lambda IIFE 确保只注册一次:
    // static bool done = []{
    //     reg.registerTask("video_transcode", []{ return new VideoTranscodeTask; });
    //     reg.registerTask("audio_extract",   []{ return new AudioExtractTask; });
    //     reg.registerTask("format_convert",  []{ return new FormatConvertTask; });
    //     return true;
    // }();
    //
    // 返回 reg 的引用
    static TaskRegistry reg;
    return reg;
}

void TaskRegistry::registerTask(const QString& id, std::function<BaseTask*()> factory)
{
    // TODO: 将工厂函数存入 m_factories[id]
    // 同时调用 factory() 获取一个实例来读取 displayName() 存入 m_names
}

BaseTask* TaskRegistry::create(const QString& id) const
{
    // TODO: 从 m_factories 查找 id，调用工厂函数创建实例
    // 找不到返回 nullptr
    return nullptr;
}

QStringList TaskRegistry::allTypeIds() const
{
    // TODO: 返回 m_factories的所有 key
    return {};
}

QString TaskRegistry::displayName(const QString& id) const
{
    // TODO: 从 m_names 查找显示名
    return {};
}
