#include "DatabaseManager.h"
#include "Utils/Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDir>

// ============================================================
//  TODO: DatabaseManager 实现
//
//  SQLite 持久化层 — 保存任务历史记录
// ============================================================

bool DatabaseManager::init()
{
    // TODO: 初始化数据库
    //
    // 步骤：
    // 1. 确定数据库路径: ~/.local/share/QtFFmpegTool/tasks.db
    //    用 QDir::homePath() + "/.local/share/QtFFmpegTool/tasks.db"
    //    用 QDir().mkpath() 确保目录存在
    //
    // 2. 打开数据库连接:
    //    m_db = QSqlDatabase::addDatabase("QSQLITE");
    //    m_db.setDatabaseName(dbPath);
    //    m_db.open();
    //
    // 3. 建表 (CREATE TABLE IF NOT EXISTS):
    //    task_history 表:
    //      - id          INTEGER PRIMARY KEY AUTOINCREMENT
    //      - task_id     TEXT UNIQUE NOT NULL
    //      - name        TEXT NOT NULL
    //      - input_path  TEXT
    //      - output_path TEXT
    //      - params_json TEXT
    //      - duration_ms INTEGER
    //      - success     INTEGER DEFAULT 0
    //      - created_at  TEXT DEFAULT (datetime('now','localtime'))
    //
    // 4. 创建索引: CREATE INDEX IF NOT EXISTS idx_created_at ON task_history(created_at DESC)
    //
    // 返回 true 成功，false 失败（记得 LOG_E 错误信息）
    return false;
}

void DatabaseManager::close()
{
    // TODO: 关闭数据库连接
}

bool DatabaseManager::saveTask(const QString &taskId, const QString &name,
                                 const QString &inputPath, const QString &outputPath,
                                 const QString &paramsJson, int durationMs, bool success)
{
    // TODO: INSERT OR REPLACE INTO task_history VALUES (?, ?, ?, ...)
    // 使用 bindValue 绑定参数
    return false;
}

QList<QVariantMap> DatabaseManager::queryHistory(int limit, int offset)
{
    // TODO: SELECT * FROM task_history ORDER BY created_at DESC LIMIT ? OFFSET ?
    // 返回 QList<QVariantMap>，每条记录是一个 QVariantMap
    return {};
}

bool DatabaseManager::deleteHistory(const QString &taskId)
{
    // TODO: DELETE FROM task_history WHERE task_id = ?
    return false;
}

void DatabaseManager::clearHistory()
{
    // TODO: DELETE FROM task_history
    // emit historyUpdated();  ← 通知 UI 刷新
}
