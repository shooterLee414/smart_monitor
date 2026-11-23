#ifndef LOGREVIEWWINDOW_H
#define LOGREVIEWWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QRadioButton>
#include <QStackedLayout>
#include "camerapreview.h"
#include "floatingcapturebutton.h"
#include <QTabBar>

class LogReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit LogReviewWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initUnderWidget();
    QTabBar* initDoubleButton();
    QWidget* initEventLogWidget();
    QWidget* initEventFilterWidget();

private:
    QWidget* top_widget;
    QWidget* under_widget;
signals:

};

#endif // LOGREVIEWWINDOW_H
