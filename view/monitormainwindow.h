#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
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
    void initBottomWidget();
private:
    QWidget* top_widget;
    QWidget* bottom_widget;

signals:
};

#endif // MONITORMAINWINDOW_H
