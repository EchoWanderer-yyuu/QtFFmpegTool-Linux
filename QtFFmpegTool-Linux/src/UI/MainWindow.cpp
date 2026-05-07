#include "MainWindow.h"
#include "Core/DatabaseManager.h"
#include "Utils/Logger.h"
#include "Utils/FileUtils.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QProcess>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QDir>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUi(this);

    m_model = new TaskModel(this);
    taskTableView->setModel(m_model);

    taskTableView->setColumnWidth(0, 200);
    taskTableView->setColumnWidth(1, 80);
    taskTableView->setColumnWidth(2, 80);
    taskTableView->setColumnWidth(3, 70);
    taskTableView->setColumnWidth(4, 80);
    taskTableView->setColumnWidth(5, 300);

    setupUiConnections();

    if (!checkFFmpeg()) {
        QTimer::singleShot(200, this, &MainWindow::onFFmpegNotFound);
    }

    m_pool.setMaxThreadCount(QThread::idealThreadCount());
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUiConnections()
{
    connect(btnAddFiles, &QPushButton::clicked, this, &MainWindow::onAddFiles);
    connect(btnStartTasks, &QPushButton::clicked, this, &MainWindow::onStartTasks);
    connect(btnCancelTask, &QPushButton::clicked, this, &MainWindow::onCancelTask);
    connect(btnRemoveTask, &QPushButton::clicked, this, &MainWindow::onRemoveTask);
    connect(btnClearDone, &QPushButton::clicked, this, [this]{ m_model->clearDoneTasks(); });

    connect(actionAddFiles, &QAction::triggered, this, &MainWindow::onAddFiles);
    connect(actionOpenOutput, &QAction::triggered, this, &MainWindow::onOpenOutput);
    connect(actionExit, &QAction::triggered, qApp, &QApplication::quit);
    connect(actionStart, &QAction::triggered, this, &MainWindow::onStartTasks);
    connect(actionCancel, &QAction::triggered, this, &MainWindow::onCancelTask);
    connect(actionRemove, &QAction::triggered, this, &MainWindow::onRemoveTask);
    connect(actionClearDone, &QAction::triggered, this, [this]{ m_model->clearDoneTasks(); });
    connect(actionCheckFFmpeg, &QAction::triggered, this, [this]{
        QProcess p; p.start("ffmpeg", {"-version"});
        if (p.waitForFinished(3000))
            QMessageBox::information(this, "FFmpeg", "FFmpeg 已安装:\n" +
                QString::fromUtf8(p.readAllStandardOutput().split('\n').first()));
        else
            QMessageBox::warning(this, "FFmpeg", "未找到 FFmpeg，请先安装！");
    });

    connect(sliderCRF, &QSlider::valueChanged, this, [this](int v){
        labelCRFValue->setText(QString::number(v));
    });

    connect(taskTableView, &QTableView::selectionChanged, this, [this]{
        bool hasSelection = taskTableView->currentIndex().isValid();
        btnCancelTask->setEnabled(hasSelection);
        btnRemoveTask->setEnabled(hasSelection);
    });

    connect(m_model, &QAbstractItemModel::rowsInserted, this, [this]{
        btnStartTasks->setEnabled(m_model->rowCount() > 0);
    });
    connect(m_model, &QAbstractItemModel::rowsRemoved, this, [this]{
        btnStartTasks->setEnabled(m_model->rowCount() > 0);
    });

    connect(m_model, &TaskModel::taskStatusChanged, this, [this](const QString& id, TaskModel::Status s){
        if (s == TaskModel::Running) {
            auto* item = m_model->itemFromId(id);
            statusBar()->showMessage("正在处理: " + (item ? item->name : id));
        }
    });
}

bool MainWindow::checkFFmpeg()
{
    QProcess p;
    p.setProgram("ffmpeg");
    p.setArguments({"-version"});
    p.setProcessChannelMode(QProcess::SeparateChannels);
    p.start();
    return p.waitForFinished(3000);
}

void MainWindow::onAddFiles()
{
    QStringList files = QFileDialog::getOpenFileNames(
        this, "选择媒体文件", QDir::homePath(),
        "媒体文件 (*.mp4 *.avi *.mkv *.mov *.wmv *.flv *.webm *.mp3 *.wav *.flac *.m4a *.ogg);;所有文件 (*)");
    if (!files.isEmpty()) addFilesToQueue(files);
}

void MainWindow::addFilesToQueue(const QStringList& paths)
{
    for (const QString& path : paths) {
        if (!FileUtils::isReadable(path)) continue;
        QString taskId = QUuid::createUuid().toString(QUuid::WithoutBraces);
        QString name   = QFileInfo(path).fileName();
        QFileInfo fi(path);
        QString outDir  = fi.absolutePath() + "/output";
        FileUtils::ensureDir(outDir);
        QString outExt  = FileUtils::supportedVideoFormats().contains(fi.suffix().toLower())
                          ? "mp4" : "mp3";
        QString outPath = FileUtils::makeUniquePath(path, outDir, outExt);
        m_model->addTask(taskId, name, outPath);
    }
}

void MainWindow::onStartTasks()
{
    for (int i = 0; i < m_model->rowCount(); ++i) {
        QModelIndex idx = m_model->index(i, 0);
        TaskItem* item = m_model->itemFromId(idx.data(Qt::UserRole).toString());
        if (!item || item->status != TaskModel::Pending) continue;
        if (m_workers.contains(item->id)) continue;

        QMap<QString, QVariant> params;
        params["codec"]       = comboCodec->currentText();
        params["preset"]      = comboPreset->currentText().split(' ').first();
        params["crf"]         = sliderCRF->value();
        params["task_type"]   = comboTaskType->currentText();

        if (spinScaleW->value() > 0) {
            params["scale_w"] = spinScaleW->value();
            params["scale_h"] = spinScaleH->value();
        }
        params["audio_codec"] = comboAudioCodec->currentText();
        params["bitrate"]     = comboAudioBitrate->currentText();

        TaskWorker::Config cfg;
        cfg.taskId     = item->id;
        cfg.inputPath  = item->inputPath;
        cfg.outputPath = item->outputPath;
        cfg.params     = params;

        auto* worker = new TaskWorker(cfg, this);
        m_workers[item->id] = worker;

        connect(worker, &TaskWorker::progressUpdated, this, &MainWindow::onTaskProgress);
        connect(worker, &TaskWorker::statusUpdated,   this, &MainWindow::onTaskStatus);
        connect(worker, &TaskWorker::completed,        this, &MainWindow::onTaskCompleted);

        m_pool.start(worker);
    }
}

void MainWindow::onTaskProgress(const QString& id, int percent)
{
    m_model->setTaskProgress(id, percent);
}

void MainWindow::onTaskStatus(const QString& id, TaskModel::Status s, const QString& msg)
{
    m_model->setTaskStatus(id, s, msg);
}

void MainWindow::onTaskCompleted(const QString& id, bool ok, const QString& msg)
{
    TaskItem* item = m_model->itemFromId(id);
    if (!item) return;

    DatabaseManager::instance().saveTask(
        item->id, item->name, item->inputPath, item->outputPath,
        "{}", item->durationMs, ok);

    if (ok) {
        statusBar()->showMessage("完成: " + item->name + " -> " + item->outputPath, 5000);
    }
    m_workers.remove(id);
}

void MainWindow::onCancelTask()
{
    QModelIndex idx = taskTableView->currentIndex();
    if (!idx.isValid()) return;
    QString id = idx.data(Qt::UserRole).toString();
    if (m_workers.contains(id)) {
        m_workers[id]->cancel();
        statusBar()->showMessage("已发送取消请求", 2000);
    }
}

void MainWindow::onRemoveTask()
{
    QModelIndex idx = taskTableView->currentIndex();
    if (!idx.isValid()) return;
    QString id = idx.data(Qt::UserRole).toString();
    if (m_workers.contains(id)) m_workers[id]->cancel();
    m_model->removeTask(idx);
}

void MainWindow::onClearDone()
{
    m_model->clearDoneTasks();
}

void MainWindow::onOpenOutput()
{
    QString outDir = QDir::homePath() + "/Videos/output";
    QDesktopServices::openUrl(QUrl::fromLocalFile(outDir));
}

void MainWindow::onFFmpegNotFound()
{
    QMessageBox::warning(this, "FFmpeg 未安装",
        "未找到 FFmpeg，请先安装:\n\n  sudo apt install ffmpeg\n\n然后重新启动程序。");
}
