#ifndef LOGREVIEWWINDOW_H
#define LOGREVIEWWINDOW_H

#include <QWidget>
#include <QTabBar>
#include "topandunder.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QLabel>
#include <QDateEdit>
#include <QComboBox>
#include <QTimeEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileInfo>

class LogReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit LogReviewWindow(QWidget *parent = nullptr);
    QTabBar* initDoubleButton();
    QWidget* initEventLogWidget();
    QWidget* initEventFilterWidget();
    void initDetail(const QVariantMap& row);
    void requestCurrentLogs();

private:
    TopAndUnder top_and_under;
    QTableWidget* table = nullptr;
    QDateEdit* date_edit = nullptr;
    QComboBox* channel_box = nullptr;
    QTimeEdit* start_time = nullptr;
    QTimeEdit* end_time = nullptr;
    QLabel* record_count = nullptr;
    QTabBar* log_tabs = nullptr;
    QTableWidget* operation_table = nullptr;

signals:
    void requestLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end);
    void requestOperationLogs();
    void requestPlayEventVideo(const QString& video_path);

public slots:
    void receiveDetailLogs(QVariantList logs);
    void receiveOperationLogs(QVariantList logs);

};

#endif // LOGREVIEWWINDOW_H
