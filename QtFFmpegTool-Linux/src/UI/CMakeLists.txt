add_library(appui STATIC
    MainWindow.cpp
    MainWindow.h
    mainwindow.ui
    TaskListWidget.cpp
    TaskListWidget.h
    TaskSettingsWidget.cpp
    TaskSettingsWidget.h
    VideoPreviewWidget.cpp
    VideoPreviewWidget.h
    HistoryWidget.cpp
    HistoryWidget.h
)
target_link_libraries(appui PRIVATE appcore Qt6::Widgets Qt6::Multimedia Qt6::Sql)
