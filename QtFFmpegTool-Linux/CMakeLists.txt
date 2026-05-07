cmake_minimum_required(VERSION 3.16)
project(QtFFmpegTool VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ---- Options ----
option(BUILD_TESTS "Build unit tests" ON)
option(ENABLE_PLUGINS "Enable plugin system" ON)

# ---- Qt6 (Linux) ----
find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Widgets Multimedia Sql Network
)

# ---- FFmpeg via pkg-config (Linux) ----
find_package(PkgConfig REQUIRED)
pkg_check_modules(AVCODEC libavcodec IMPORTED_TARGET)
pkg_check_modules(AVFORMAT libavformat IMPORTED_TARGET)
pkg_check_modules(AVFILTER libavfilter IMPORTED_TARGET)
pkg_check_modules(AVUTIL libavutil IMPORTED_TARGET)
pkg_check_modules(SWSCALE libswscale IMPORTED_TARGET)
pkg_check_modules(SWRESAMPLE libswresample IMPORTED_TARGET)

# ---- Source tree ----
add_subdirectory(src)

# ---- App executable ----
add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Multimedia
    Qt6::Sql Qt6::Network
    appcore
    appui
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    PkgConfig::AVCODEC PkgConfig::AVFORMAT
    PkgConfig::AVFILTER PkgConfig::AVUTIL
    PkgConfig::SWSCALE PkgConfig::SWRESAMPLE
)

# Install rules
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
