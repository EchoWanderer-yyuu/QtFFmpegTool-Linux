#pragma once
#include "Tasks/TaskRegistry.h"

// ============================================================
//  TODO: VideoTranscodeTask — 视频转码任务
//
//  继承 BaseTask，实现视频转码的 ffmpeg 参数构建逻辑。
//
//  ffmpegArgs() 需要构建类似这样的参数：
//    -y -i input.mp4 -c:v libx264 -preset medium -crf 23
//       [-vf scale=1920:1080] [-b:v 5M] -c:a aac output.mp4
//
//  从 params 中读取：
//    - "codec" / "codec_video" → 视频编码器 (默认 libx264)
//    - "preset"              → 编码预设 (默认 medium)
//    - "crf"                 → 画质 (默认 23, 范围 0-51)
//    - "scale_w", "scale_h"  → 分辨率缩放（可选）
//    - "bitrate_v"           → 视频码率（可选）
//    - "audio_codec"         → 音频编码器（可选）
// ============================================================

class VideoTranscodeTask : public BaseTask {
    Q_OBJECT
public:
    QString typeId()   const override { return "video_transcode"; }
    QString displayName() const override { return "视频转码"; }

    QStringList ffmpegArgs(const QString& in, const QString& out,
                           const QMap<QString,QVariant>& p) const override
    {
        // TODO: 构建视频转码的 ffmpeg 参数列表
        //
        // 提示：参考 FFmpegProcessor::buildArgs() 的参数格式
        // 但这里只关注视频转码场景的特定参数组合
        return {};
    }
};
