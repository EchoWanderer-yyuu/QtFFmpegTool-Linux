#pragma once
#include "Tasks/TaskRegistry.h"

// ============================================================
//  TODO: FormatConvertTask — 格式转换任务
//
//  快速格式转换（容器格式转换，不重新编码）
//
//  ffmpegArgs() 需要构建：
//    模式1（快速，直接拷贝流）:
//      -y -i input.avi -c copy output.mp4
//
//    模式2（重新编码）:
//      -y -i input.avi -c:v libx264 -c:a aac output.mp4
//
//  从 params 中读取：
//    - "fast" → true 时用 -c copy（流拷贝，极快）
// ============================================================

class FormatConvertTask : public BaseTask {
    Q_OBJECT
public:
    QString typeId()       const override { return "format_convert"; }
    QString displayName()  const override { return "格式转换"; }

    QStringList ffmpegArgs(const QString& in, const QString& out,
                           const QMap<QString,QVariant>& p) const override
    {
        // TODO: 构建格式转换的 ffmpeg 参数列表
        //
        // 提示：
        //   if (p.value("fast", true).toBool())
        //       return {"-y", "-i", in, "-c", "copy", out};  // 流拷贝
        //   else
        //       return {"-y", "-i", in, "-c:v", "libx264", "-c:a", "aac", out};
        return {};
    }
};
