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
    void requestEventLogPage(int page);

    TopAndUnder top_and_under;
    QTableWidget* table = nullptr;
    QDateEdit* date_edit = nullptr;
    QComboBox* channel_box = nullptr;
    QTimeEdit* start_time = nullptr;
    QTimeEdit* end_time = nullptr;
    QLabel* record_count = nullptr;
    QLabel* event_page_label = nullptr;
    QPushButton* previous_event_page_button = nullptr;
    QPushButton* next_event_page_button = nullptr;
    int current_event_page = 1;
    QTabBar* log_tabs = nullptr;
    QTableWidget* operation_table = nullptr;

signals:
    void requestLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end, int page);
    void requestOperationLogs();
    void requestPlayEventVideo(const QString& video_path);
    void requestViewEventPictures(int event_id);

public slots:
    void receiveDetailLogs(QVariantList logs, int page, int page_count, int total_count);
    void receiveOperationLogs(QVariantList logs);
    void updateDiskStatus(double percent, bool is_low){
        top_and_under.updateDiskStatus(percent, is_low);
    }

};

#endif // LOGREVIEWWINDOW_H
