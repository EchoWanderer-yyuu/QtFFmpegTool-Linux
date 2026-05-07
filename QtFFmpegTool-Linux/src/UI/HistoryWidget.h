#pragma once
#include <QWidget>
class QTableWidget;

class HistoryWidget : public QWidget { Q_OBJECT
public:
    explicit HistoryWidget(QWidget* parent = nullptr);

private slots:
    void reloadHistory();

private:
    QTableWidget* m_table;
};