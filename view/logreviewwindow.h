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

class LogReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit LogReviewWindow(QWidget *parent = nullptr);
    QTabBar* initDoubleButton();
    QWidget* initEventLogWidget();
    QWidget* initEventFilterWidget();
    void initDetail();

private:
    TopAndUnder top_and_under;
    QTableWidget* table = nullptr;

signals:

public slots:
    void receiveDetailLogs(QVariantList logs);

};

#endif // LOGREVIEWWINDOW_H
