#pragma once
#include <QMainWindow>
#include "ui_mainwindow.h"
#include <QThreadPool>
#include <QMap>
#include "Core/TaskModel.h"
#include "Core/TaskWorker.h"

class TaskModel;

class MainWindow : public QMainWindow, private Ui::MainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onAddFiles();
    void onStartTasks();
    void onCancelTask();
    void onRemoveTask();
    void onClearDone();
    void onOpenOutput();
    void onTaskProgress(const QString& id, int percent);
    void onTaskStatus(const QString& id, TaskModel::Status s, const QString& msg);
    void onTaskCompleted(const QString& id, bool ok, const QString& msg);
    void onFFmpegNotFound();

private:
    void setupUiConnections();
    bool checkFFmpeg();
    void addFilesToQueue(const QStringList& paths);

    TaskModel*           m_model    = nullptr;
    QMap<QString, TaskWorker*> m_workers;
    QThreadPool          m_pool;
};
