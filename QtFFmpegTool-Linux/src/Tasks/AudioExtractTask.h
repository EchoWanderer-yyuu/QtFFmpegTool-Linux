#pragma once
#include "Tasks/TaskRegistry.h"

// ============================================================
//  TODO: AudioExtractTask — 音频提取任务
//
//  从视频文件中提取音频轨道（如 mp4 → mp3）
//
//  ffmpegArgs() 需要构建：
//    -y -i input.mp4 -vn -c:a libmp3lame -b:a 192k output.mp3
//
//  关键参数：
//    -vn          → 不包含视频轨道（no video）
//    -c:a libmp3lame → 音频编码器（默认）
//    -b:a 192k   → 音频码率
// ============================================================

class AudioExtractTask : public BaseTask {
    Q_OBJECT
public:
    QString typeId()       const override { return "audio_extract"; }
    QString displayName()   const override { return "音频提取"; }

    QStringList ffmpegArgs(const QString& in, const QString& out,
                           const QMap<QString,QVariant>& p) const override
    {
        // TODO: 构建音频提取的 ffmpeg 参数列表
        // 关键：添加 "-vn" 参数去掉视频轨道
        return {};
    }
};
