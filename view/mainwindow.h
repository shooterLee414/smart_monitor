#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QButtonGroup>
#include <QStackedWidget>
#include "monitormainwindow.h"
#include "normalvideoreviewwindow.h"

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void initLeftWidget();
    void setActiveNavigate(int page_id);
    void initRightWidget();

private:
    QWidget* left_widget = nullptr;
    QButtonGroup* navigate_group = nullptr;
    QStackedWidget* right_stack = nullptr;

signals:
    void pageRequested(int page_id);
    void accountRequested();
};

#endif // MAINWINDOW_H
