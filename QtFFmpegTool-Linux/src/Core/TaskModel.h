#pragma once
#include <QObject>
#include <QAbstractItemModel>
#include <QIcon>

struct TaskItem;

class TaskModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    enum Status { Pending = 0, Running = 1, Done = 2, Failed = 3, Cancelled = 4 };
    Q_ENUM(Status)

    enum Columns { ColName = 0, ColStatus, ColProgress, ColDuration, ColSize, ColOutput, _COUNT };
    static constexpr int ColCount = _COUNT;

    explicit TaskModel(QObject *parent = nullptr);
    ~TaskModel();

    // ── Qt Model/View 接口 ──
    // TODO: 实现 QAbstractItemModel 的纯虚函数
    // 参考: https://doc.qt.io/qt-6/qabstractitemmodel.html
    QModelIndex index(int row, int col, const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &) const override;
    int rowCount(const QModelIndex &parent = QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent = QModelIndex{}) const override;
    QVariant headerData(int section, Qt::Orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &) const override;

    // ── 任务管理接口 ──
    void addTask(const QString &taskId, const QString &name, const QString &outputPath);
    void removeTask(const QModelIndex &idx);
    void setTaskProgress(const QString &taskId, int percent);
    void setTaskStatus(const QString &taskId, Status status, const QString &msg = {});
    void clearDoneTasks();

    TaskItem *itemFromId(const QString &taskId) const;

signals:
    void taskStatusChanged(const QString &taskId, Status status);

private:
    QVector<TaskItem *> m_tasks;
};

// ──────────────────────────────────────────────
//  TODO: 你需要实现的部分
//
//  1. TaskItem 结构体 — 存储单个任务的所有信息
//     (id, name, inputPath, outputPath, status, progress, durationMs, ...)
//
//  2. Model/View 方法 — 让 QTableView 能显示任务列表
//     - index() / parent() / rowCount() / columnCount()
//     - headerData() — 返回列标题 ("任务", "状态", "进度", ...)
//     - data()        — 返回每个单元格的数据
//     - flags()       — 返回单元格属性 (可选、可选中)
//
//  3. 任务管理方法
//     - addTask()      → 向 m_tasks 添加新任务，触发 beginInsertRows / endInsertRows
//     - removeTask()   → 删除任务，触发 beginRemoveRows / endRemoveRows
//     - setTaskProgress() → 更新进度，触发 dataChanged 信号
//     - setTaskStatus()   → 更新状态，触发 dataChanged + taskStatusChanged
//     - clearDoneTasks()  → 清除已完成/已取消的任务
//     - itemFromId()      → 按 ID 查找 TaskItem
//
//  关键知识点：
//  - QAbstractItemModel 的 beginInsertRows / endInsertRows 必须成对调用
//  - dataChanged 信号通知视图刷新特定单元格
//  - Status 枚举用于状态机: Pending -> Running -> Done/Failed/Cancelled
// ──────────────────────────────────────────────

struct TaskItem {
    QString id;
    QString name;
    QString inputPath;
    QString outputPath;
    TaskModel::Status status = TaskModel::Pending;
    int progress = 0;
    qint64 durationMs = 0;
    qint64 sizeBytes = 0;
    QString errorMsg;
    QDateTime createdAt = QDateTime::currentDateTime();
    QDateTime finishedAt;
};
