#include "FFmpegProcessor.h"
#include "Logger.h"
#include <QProcess>
#include <QFileInfo>
#include <QRegularExpression>

// ============================================================
//  TODO: FFmpegProcessor 实现
//
//  FFmpeg 封装层 — 探测媒体信息 + 构建转码参数
// ============================================================

FFmpegProcessor::FFmpegProcessor(QObject *parent)
    : QObject(parent)
{
    // TODO: 初始化（如果需要）
}

FFmpegProcessor::~FFmpegProcessor() = default;

QMap<QString, QVariant> FFmpegProcessor::probe(const QString &path) const
{
    // TODO: 用 ffprobe 获取媒体文件元数据
    //
    // 步骤：
    // 1. 创建 QProcess，程序设为 "ffprobe"
    // 2. 参数: {"-v", "error", "-show_entries", "format=duration,size,bit_rate",
    //           "-of", "default=noprint_wrappers=1", path}
    // 3. 启动进程，等待完成 (waitForFinished 10秒)
    // 4. 解析输出:
    //    - duration=123.456 → meta["duration_s"]
    //    - bit_rate=5000000  → meta["bitrate"]
    // 5. 返回 QMap（至少包含 path, filename, size_bytes）
    //
    // 提示：用 QRegularExpression 正则匹配 key=value 格式
    return {};
}

QList<FFmpegProcessor::StreamInfo> FFmpegProcessor::getStreams(const QString &path) const
{
    // TODO: 用 libav* C API 获取音视频流详细信息
    //
    // 步骤：
    // 1. AVFormatContext *fmtCtx = nullptr;
    // 2. avformat_open_input(&fmtCtx, path.toUtf8().constData(), nullptr, nullptr)
    // 3. avformat_find_stream_info(fmtCtx, nullptr)
    // 4. 遍历 fmtCtx->streams[0..nb_streams-1]:
    //    - st = fmtCtx->streams[i]
    //    - cp = st->codecpar
    //    - if (cp->codec_type == AVMEDIA_TYPE_VIDEO) → 填充视频信息
    //      (codec_name, width, height, fps via av_q2d(st->avg_frame_rate))
    //    - if (cp->codec_type == AVMEDIA_TYPE_AUDIO) → 填充音频信息
    //      (sample_rate, channels, bitrate)
    // 5. avformat_close_input(&fmtCtx) 释放资源
    //
    // 返回 QList<StreamInfo>
    return {};
}

QStringList FFmpegProcessor::buildArgs(const QString &inputPath,
                                       const QString &outputPath,
                                       const QMap<QString, QVariant> &params)
{
    // ============================================================
    //  TODO: 最核心的方法！构建 ffmpeg 命令行参数
    //
    //  这是整个项目最关键的业务逻辑。
    //  根据用户在 UI 上选择的参数，构建出正确的 ffmpeg CLI 参数列表。
    //
    //  示例输出：
    //    {"-y", "-progress", "pipe:1", "-nostats",
    //     "-i", "input.mp4",
    //     "-c:v", "libx264", "-preset", "medium", "-crf", "23",
    //     "-c:a", "aac", "-b:a", "192k",
    //     "output.mp4"}
    //
    //  需要处理的参数（从 params QMap 中读取）：
    //
    //  ┌──────────────┬──────────────────────────────────┐
    //  │ 参数 key      │ ffmpeg 对应参数                   │
    //  ├──────────────┼──────────────────────────────────┤
    //  │ codec_video   │ -c:v libx264 / libx265 / copy   │
    //  │ crf           │ -crf 23 (0-51, 越小质量越好)     │
    //  │ preset        │ -preset medium/ultrafast/...     │
    //  │ video_bitrate │ -b:v 5M                          │
    //  │ scale_w/h     │ -vf scale=W:H                    │
    //  │ codec_audio   │ -c:a aac / libmp3lame / copy     │
    //  │ audio_bitrate │ -b:a 192k                        │
    //  │ sample_rate   │ -ar 44100                        │
    //  │ audio_only    │ -vn (无视频轨道)                  │
    //  │ start_time    │ -ss 00:01:00 (起始时间)          │
    //  │ duration      │ -t 00:05:00 (裁剪时长)           │
    //  └──────────────┴──────────────────────────────────┘
    //
    //  固定参数（始终添加）：
    //    -y                    → 覆盖输出文件
    //    -progress pipe:1      → 输出进度到 stdout（供 parseProgress 解析）
    //    -nostats              → 减少噪音输出
    //    -i inputPath          → 输入文件
    //    outputPath            → 输出文件（最后一个参数）
    // ============================================================

    QStringList args;

    // TODO: 添加固定参数
    // args << "-y" << "-progress" << "pipe:1" << "-nostats";

    // TODO: 添加输入文件
    // args << "-i" << inputPath;

    // TODO: 根据 params 构建 -c:v, -preset, -crf 等视频参数

    // TODO: 根据 params 构建 -c:a, -b:a 等音频参数

    // TODO: 如果有分辨率缩放，添加 -vf scale=W:H

    // TODO: 如果是纯音频提取模式，添加 -vn

    // TODO: 添加输出路径作为最后参数
    // args << outputPath;

    return args;
}

void FFmpegProcessor::cancel()
{
    m_cancelled = true;
}
