#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QRadioButton>
#include <QStackedLayout>

class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initRightWidget();
private:
    QWidget* top_widget;
    QWidget* right_widget;

signals:
};

#endif // MONITORMAINWINDOW_H
