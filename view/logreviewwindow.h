#ifndef LOGREVIEWWINDOW_H
#define LOGREVIEWWINDOW_H

#include <QWidget>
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
    void initDetail();

private:
    QWidget* top_widget;
    QWidget* under_widget;
signals:

};

#endif // LOGREVIEWWINDOW_H
