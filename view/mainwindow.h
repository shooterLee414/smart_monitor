#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QButtonGroup>
#include <QStackedWidget>
#include "monitormainwindow.h"
#include "normalvideoreviewwindow.h"
#include "controller/logincontroller.h"
#include <array>

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void initLeftWidget();
    void setActiveNavigate(int page_id);
    void initRightWidget();
    std::array<QByteArray, 4> loadChannelBindings();

private:
    QWidget* left_widget = nullptr;
    QButtonGroup* navigate_group = nullptr;
    QStackedWidget* right_stack = nullptr;
    QPushButton* login_head;
    QLabel* login_name;
    QLabel* login_status;
    bool whether_login = false;
    QHBoxLayout* login_layout;
    QPushButton* out_button;


signals:
    void pageRequested(int page_id);
    void accountRequested();
};

#endif // MAINWINDOW_H
