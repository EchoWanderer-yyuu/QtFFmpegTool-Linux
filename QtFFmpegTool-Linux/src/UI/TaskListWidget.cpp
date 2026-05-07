#include "TaskListWidget.h"
#include "Core/TaskModel.h"
#include <QTreeView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QToolBar>

TaskListWidget::TaskListWidget(TaskModel* model, QWidget* parent)
    : QWidget(parent), m_model(model)
{
    setupUi();
}

void TaskListWidget::setupUi()
{
    m_tree = new QTreeView(this);
    m_tree->setModel(m_model);
    m_tree->setSelectionBehavior(QTreeView::SelectRows);
    m_tree->setAlternatingRowColors(true);
    m_tree->setColumnWidth(0, 280);
    m_tree->setColumnWidth(1, 80);
    m_tree->setColumnWidth(2, 120);
    m_tree->setColumnWidth(3, 80);
    m_tree->setColumnWidth(4, 100);
    m_tree->setColumnHidden(5, true); // full output path hidden

    // Toolbar
    QToolBar* bar = new QToolBar(this);
    QPushButton* btnAdd    = new QPushButton("添加文件", this);
    QPushButton* btnStart  = new QPushButton("开始处理", this);
    QPushButton* btnCancel = new QPushButton("取消", this);
    QPushButton* btnRemove = new QPushButton("移除", this);
    bar->addWidget(btnAdd);
    bar->addSeparator();
    bar->addWidget(btnStart);
    bar->addWidget(btnCancel);
    bar->addWidget(btnRemove);
    bar->setMovable(false);

    connect(btnAdd,    &QPushButton::clicked, this, &TaskListWidget::addFilesRequested);
    connect(btnStart,  &QPushButton::clicked, this, &TaskListWidget::startRequested);
    connect(btnCancel, &QPushButton::clicked, this, &TaskListWidget::cancelRequested);
    connect(btnRemove, &QPushButton::clicked, this, &TaskListWidget::removeRequested);

    QVBoxLayout* v = new QVBoxLayout(this);
    v->setContentsMargins(0,0,0,0);
    v->addWidget(bar);
    v->addWidget(m_tree);
    setLayout(v);
}