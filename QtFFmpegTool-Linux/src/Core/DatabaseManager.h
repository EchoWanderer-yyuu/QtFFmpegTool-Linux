#pragma once
#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariantMap>
#include <QStringList>

class DatabaseManager : public QObject {
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr) : QObject(parent) {}

    bool init();
    void close();

    // CRUD 操作
    bool saveTask(const QString &taskId, const QString &name,
                  const QString &inputPath = {}, const QString &outputPath = {},
                  const QString &paramsJson = {}, int durationMs = 0, bool success = false);

    QList<QVariantMap> queryHistory(int limit = 50, int offset = 0);
    bool deleteHistory(const QString &taskId);
    void clearHistory();

signals:
    void historyUpdated();

private:
    QSqlDatabase m_db;
};

// ============================================================
//  TODO: 你需要实现的部分
//
//  DatabaseManager 负责 SQLite 数据库操作：
//
//  init() — 初始化数据库
//    - 创建 ~/.local/share/QtFFmpegTool/tasks.db
//    - 建表 task_history (id, task_id, name, input_path, output_path,
//      params_json, duration_ms, success, created_at)
//    - 创建索引加速查询
//
//  saveTask() — 保存/更新任务记录 (INSERT OR REPLACE)
//  queryHistory() — 分页查询历史记录
//  deleteHistory() — 删除单条记录
//  clearHistory() — 清空所有记录
//
//  关键知识点：
//  - Qt SQL 模块: QSqlDatabase, QSqlQuery
//  - SQLite 的 datetime('now','localtime')
//  - 参数化查询防 SQL 注入 (bindValue)
// ============================================================
