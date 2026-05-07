#include "HistoryWidget.h"
#include "Core/DatabaseManager.h"
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QHBoxLayout>
#include <QHeaderView>

HistoryWidget::HistoryWidget(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* v = new QVBoxLayout(this);

    // Header
    QHBoxLayout* h = new QHBoxLayout;
    h->addWidget(new QLabel("处理历史"));
    QPushButton* btnRefresh = new QPushButton("刷新", this);
    QPushButton* btnClear   = new QPushButton("清空", this);
    h->addStretch();
    h->addWidget(btnRefresh);
    h->addWidget(btnClear);
    v->addLayout(h);

    // Table
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"文件名","任务类型","耗时","状态","输出路径"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QTableView::SelectRows);
    m_table->verticalHeader()->setVisible(false);
    v->addWidget(m_table);

    connect(btnRefresh, &QPushButton::clicked, this, &HistoryWidget::reloadHistory);
    connect(btnClear,   &QPushButton::clicked, this, [this]{
        DatabaseManager::instance().clearHistory();
        reloadHistory();
    });

    connect(&DatabaseManager::instance(), &DatabaseManager::historyUpdated, this, &HistoryWidget::reloadHistory);

    reloadHistory();
}

void HistoryWidget::reloadHistory()
{
    auto rows = DatabaseManager::instance().queryHistory(200);
    m_table->setRowCount(rows.size());
    int r = 0;
    for (const QVariantMap& row : rows) {
        m_table->setItem(r, 0, new QTableWidgetItem(row["name"].toString()));
        m_table->setItem(r, 1, new QTableWidgetItem(row["task_id"].toString().left(8)));
        m_table->setItem(r, 2, new QTableWidgetItem(
            QString::number(row["duration_ms"].toInt() / 1000.0, 'f', 1) + "s"));
        m_table->setItem(r, 3, new QTableWidgetItem(
            row["success"].toInt() ? "成功" : "失败"));
        m_table->setItem(r, 4, new QTableWidgetItem(row["output_path"].toString()));
        ++r;
    }
}