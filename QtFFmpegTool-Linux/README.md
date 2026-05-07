# QtFFmpegTool - 桌面媒体工具箱

基于 Qt6 + FFmpeg 的跨平台桌面媒体处理工具。

## 环境要求 (Linux)

```bash
# Qt6
sudo apt install qt6-base-dev qt6-multimedia-dev

# FFmpeg 开发库
sudo apt install libavcodec-dev libavformat-dev libavfilter-dev \
     libavutil-dev libswscale-dev libswresample-dev ffmpeg

# 构建工具
sudo apt install cmake build-essential ninja-build
```

## 构建

```bash
mkdir build && cd build
cmake .. -G Ninja
ninja
```

## 运行

```bash
./QtFFmpegTool
```

## 项目结构

```
├── CMakeLists.txt              # 根构建配置（Linux 专用）
├── src/
│   ├── main.cpp                # 入口 ✅ 已提供
│   ├── CMakeLists.txt          # 源码树配置
│   │
│   ├── Core/                   # 📝 核心逻辑（你需要实现的部分）
│   │   ├── TaskModel.h/cpp         # 数据模型 (QAbstractTableModel)
│   │   ├── TaskWorker.h/cpp        # 多线程任务执行器 (QRunnable)
│   │   └── DatabaseManager.h/cpp   # SQLite 持久化层
│   │
│   ├── FFmpeg/                 # 📝 FFmpeg 封装层（你需要实现的部分）
│   │   └── FFmpegProcessor.h/cpp   # 参数构建 + 媒体探测
│   │
│   ├── Tasks/                  # 📝 任务类型（你需要实现的部分）
│   │   ├── TaskRegistry.h/cpp      # 插件化注册表 (工厂模式)
│   │   ├── VideoTranscodeTask      # 视频转码
│   │   ├── AudioExtractTask        # 音频提取
│   │   └── FormatConvertTask       # 格式转换
│   │
│   ├── Plugins/                # ✅ 插件接口定义
│   │   └── PluginInterface.h
│   │
│   ├── Utils/                  # ✅ 工具类（已提供完整实现）
│   │   ├── Logger.h/cpp            # 日志系统
│   │   └── FileUtils.h/cpp          # 文件操作辅助
│   │
│   └── UI/                     # ✅ 界面层（已提供完整实现）
│       ├── MainWindow.h/cpp/ui    # 主窗口（含 .ui 设计文件）
│       ├── TaskListWidget.h/cpp    # 任务列表控件
│       ├── TaskSettingsWidget      # 任务设置面板
│       ├── VideoPreviewWidget      # 视频预览组件
│       └── HistoryWidget           # 历史记录组件
```

## 你需要实现的核心文件（带 TODO 注释）

| 文件 | 核心知识点 | 难度 |
|------|-----------|------|
| **TaskModel** | QAbstractItemModel / Model-View 架构 / 状态机 | ⭐⭐ |
| **TaskWorker** | QRunnable + QProcess + 多线程并发 + 进度解析 | ⭐⭐⭐ |
| **DatabaseManager** | SQLite / QSqlDatabase / CRUD 操作 | ⭐⭐ |
| **FFmpegProcessor** | FFmpeg C API (libav*) / ffprobe / 正则解析 | ⭐⭐⭐ |
| **buildArgs()** | ffmpeg CLI 参数构建（最核心业务逻辑） | ⭐⭐⭐ |
| **TaskRegistry** | 单例模式 / 工厂模式 / 策略模式 | ⭐⭐ |
| **VideoTranscodeTask** | 视频编码参数组合 | ⭐⭐ |
| **AudioExtractTask** | 音频轨道提取 (-vn) | ⭐ |
| **FormatConvertTask** | 流拷贝 vs 重编码 (-c copy) | ⭐ |

## 学习建议

1. **从 TaskModel 开始** — 理解 Qt 的 Model/View 架构
2. **然后 DatabaseManager** — SQLite CRUD 很直观
3. **接着 TaskRegistry + 三个 Task 类** — 设计模式练习
4. **再是 FFmpegProcessor::buildArgs()** — 最核心的 ffmpeg 参数逻辑
5. **最后 TaskWorker::run()** — 把所有东西串起来，多线程执行
6. **跑通后优化** — 进度解析、取消机制、错误处理
