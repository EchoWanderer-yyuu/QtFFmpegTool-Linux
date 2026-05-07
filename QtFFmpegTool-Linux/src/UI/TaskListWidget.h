#pragma once
#include <QWidget>
#include <QItemSelection>
class TaskModel;

class TaskListWidget : public QWidget {
    Q_OBJECT
public:
    explicit TaskListWidget(TaskModel* model, QWidget* parent = nullptr);
    QModelIndex currentIndex() const { return m_tree->currentIndex(); }

signals:
    void addFilesRequested();
    void startRequested();
    void cancelRequested();
    void removeRequested();

private:
    void setupUi();
    QTreeView* m_tree;
    TaskModel* m_model;
};
