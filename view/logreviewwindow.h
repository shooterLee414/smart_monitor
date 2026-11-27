#ifndef LOGREVIEWWINDOW_H
#define LOGREVIEWWINDOW_H

#include <QWidget>
#include <QTabBar>
#include "topandunder.h"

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
signals:

};

#endif // LOGREVIEWWINDOW_H
