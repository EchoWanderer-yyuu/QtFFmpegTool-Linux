#include "TaskModel.h"
#include "Logger.h"
#include <QFileInfo>

// ============================================================
//  TODO: TaskModel 实现
//
//  这是项目的核心数据模型，负责：
//  1. 管理任务列表 (m_tasks)
//  2. 向 QTableView 提供数据 (Model/View 架构)
//  3. 维护任务状态机 (Pending -> Running -> Done/Failed)
//
//  请实现以下所有方法，每个方法都有详细注释说明作用。
// ============================================================

TaskModel::TaskModel(QObject *parent)
    : QAbstractItemModel(parent)
{
    // TODO: 初始化（如果需要）
}

TaskModel::~TaskModel()
{
    // TODO: 清理 m_tasks 中所有 TaskItem 的内存
    // 提示: for (auto* item : m_tasks) delete item;
}

// ── Model/View 纯虚函数实现 ──

QModelIndex TaskModel::index(int row, int col, const QModelIndex &parent) const
{
    // TODO: 创建并返回指定行/列的 QModelIndex
    // 提示: 用 createIndex(row, col, m_tasks[row]) 将 TaskItem* 作为内部指针
    return {};
}

QModelIndex TaskModel::parent(const QModelIndex &) const
{
    // TODO: 我们的模型是扁平列表（没有父子关系），所以总是返回空索引
    return {};
}

int TaskModel::rowCount(const QModelIndex &parent) const
{
    // TODO: 返回任务数量（非 parent 时返回 m_tasks.size()）
    return 0;
}

int TaskModel::columnCount(const QModelIndex &parent) const
{
    // TODO: 返回列数（ColCount）
    return 0;
}

QVariant TaskModel::headerData(int section, Qt::Orientation orient, int role) const
{
    // TODO: 返回列标题
    // ColName="任务", ColStatus="状态", ColProgress="进度", ...
    return {};
}

QVariant TaskModel::data(const QModelIndex &idx, int role) const
{
    // TODO: 最核心的方法！返回单元格数据
    //
    // role == Qt::DisplayRole 时:
    //   - ColName    → item->name
    //   - ColStatus → 根据状态返回 "等待"/"处理中"/"完成"/"失败"
    //   - ColProgress → item->progress
    //   - ColDuration → 格式化耗时 "1.5s"
    //   - ColSize     → 文件大小或 "-"
    //   - ColOutput   → 输出路径
    //
    // role == Qt::UserRole 时:
    //   - 返回 item->id （用于按 ID 查找任务）
    //
    // 提示: 用 static_cast<TaskItem*>(idx.internalPointer()) 获取 TaskItem*
    return {};
}

Qt::ItemFlags TaskModel::flags(const QModelIndex &idx) const
{
    // TODO: 返回单元格标志
    // 有效索引 → Qt::ItemIsSelectable | Qt::ItemIsEnabled
    // 无效索引 → Qt::NoItemFlags
    return Qt::NoItemFlags;
}

// ── 任务管理方法 ──

void TaskModel::addTask(const QString &taskId, const QString &name, const QString &outputPath)
{
    // TODO: 添加新任务到列表
    // 步骤:
    // 1. int row = m_tasks.size();
    // 2. beginInsertRows({}, row, row);  ← 必须调用！通知视图插入行
    // 3. new TaskItem{taskId, name, {}, outputPath} 并 append 到 m_tasks
    // 4. endInsertRows();                ← 必须调用！
}

void TaskModel::removeTask(const QModelIndex &idx)
{
    // TODO: 删除指定行的任务
    // 步骤:
    // 1. 检查 idx.isValid()
    // 2. beginRemoveRows({}, row, row);
    // 3. delete m_tasks.takeAt(row);
    // 4. endRemoveRows();
}

void TaskModel::setTaskProgress(const QString &taskId, int percent)
{
    // TODO: 更新任务进度
    // 步骤:
    // 1. 遍历 m_tasks 找到匹配的 task
    // 2. 更新 item->progress = percent
    // 3. emit dataChanged(该行的进度列索引);  ← 通知视图刷新
}

void TaskModel::setTaskStatus(const QString &taskId, Status status, const QString &msg)
{
    // TODO: 更新任务状态（核心状态机逻辑）
    // 步骤:
    // 1. 遍历找到任务
    // 2. 更新 item->status = status
    // 3. 如果是终态(Done/Failed)，记录 finishedAt 和 durationMs
    // 4. emit dataChanged(状态列和进度列)
    // 5. emit taskStatusChanged(taskId, status);  ← 供 MainWindow 监听
}

void TaskModel::clearDoneTasks()
{
    // TODO: 清除所有已完成/已取消的任务
    // 提示: 从后往前遍历，找到最后一个非Done/NonCancelled的位置
    //       然后 batch remove
}

TaskItem *TaskModel::itemFromId(const QString &taskId) const
{
    // TODO: 按 taskId 查找 TaskItem*
    // 遍历 m_tasks，匹配 id 后返回指针
    return nullptr;
}
