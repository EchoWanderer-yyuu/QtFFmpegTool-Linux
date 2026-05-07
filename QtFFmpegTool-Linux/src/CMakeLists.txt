# ---- Core library (appcore) — 核心业务逻辑（你需要实现的部分） ----
add_library(appcore STATIC
    Core/TaskModel.cpp
    Core/TaskModel.h
    Core/TaskWorker.cpp
    Core/TaskWorker.h
    Core/DatabaseManager.cpp
    Core/DatabaseManager.h
    FFmpeg/FFmpegProcessor.cpp
    FFmpeg/FFmpegProcessor.h
    Tasks/VideoTranscodeTask.cpp
    Tasks/VideoTranscodeTask.h
    Tasks/AudioExtractTask.cpp
    Tasks/AudioExtractTask.h
    Tasks/FormatConvertTask.cpp
    Tasks/FormatConvertTask.h
    Tasks/TaskRegistry.cpp
    Tasks/TaskRegistry.h
    Plugins/PluginInterface.h
    Utils/Logger.cpp
    Utils/Logger.h
    Utils/FileUtils.cpp
    Utils/FileUtils.h
)

target_include_directories(appcore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/FFmpeg
)

target_link_libraries(appcore PUBLIC
    Qt6::Core Qt6::Sql
    PkgConfig::AVCODEC PkgConfig::AVFORMAT
    PkgConfig::AVFILTER PkgConfig::AVUTIL
    PkgConfig::SWSCALE PkgConfig::SWRESAMPLE
)

# ---- UI library (appui) — 界面层（已提供完整实现） ----
add_subdirectory(UI)
