#pragma once
// FFmpeg C API 头文件（Linux 上通过 pkg-config 自动找到）
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavfilter/avfilter.h>
#include <libavutil/opt.h>
}

#include <QObject>
#include <QString>
#include <QMap>
#include <QVariant>

class FFmpegProcessor : public QObject
{
    Q_OBJECT

public:
    explicit FFmpegProcessor(QObject *parent = nullptr);
    ~FFmpegProcessor();

    // 探测媒体文件元数据（用 ffprobe）
    QMap<QString, QVariant> probe(const QString &path) const;

    // 获取音视频流信息（用 libav* C API）
    struct StreamInfo {
        int index;
        QString codecName;
        int width = 0, height = 0;
        double fps = 0;
        int sampleRate = 0;
        int channels = 0;
        int bitrate = 0;
    };
    QList<StreamInfo> getStreams(const QString &path) const;

    // 根据任务参数构建 ffmpeg 命令行参数列表（静态方法，核心！）
    static QStringList buildArgs(const QString &inputPath,
                                 const QString &outputPath,
                                 const QMap<QString, QVariant> &params);

signals:
    void progress(int percent);
    void errorOccurred(const QString &msg);
    void finished(bool success, const QString &msg);

public slots:
    void cancel();

private:
    bool m_cancelled = false;
};

// ============================================================
//  TODO: 你需要实现的部分
//
//  FFmpegProcessor 是 FFmpeg 封装层：
//
//  probe(path) — 调用 ffprobe 获取媒体信息
//    - QProcess 执行 "ffprobe -v error -show_entries ..."
//    - 解析输出获取 duration, bitrate 等
//
//  getStreams(path) — 用 libavformat C API 打开文件读取流信息
//    - avformat_open_input() → avformat_find_stream_info()
//    - 遍历 fmtCtx->nb_streams 获取每个流的 codec/分辨率/帧率等
//    - 区分 AVMEDIA_TYPE_VIDEO 和 AVMEDIA_TYPE_AUDIO
//
//  buildArgs() — 最核心的方法！根据用户参数构建 ffmpeg CLI 参数
//    - 输入: inputPath, outputPath, params (codec, crf, preset, scale, ...)
//    - 输出: QStringList {"-y", "-i", "input.mp4", "-c:v", "libx264", ...}
//    - 这是 TaskWorker::run() 直接调用的方法
//
//  关键知识点：
//  - FFmpeg C API: AVFormatContext, AVCodecParameters, av_q2d()
//  - QProcess 调用外部程序 (ffprobe)
//  - 命令行参数构建逻辑（编码器、预设、CRF、分辨率、音频...）
// ============================================================
