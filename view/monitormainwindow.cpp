#include "monitormainwindow.h"
#include <QDateTime>
#include <QTimer>
#include <QLocale>

MonitorMainWindow::MonitorMainWindow(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    this->initRightWidget();

    QVBoxLayout* page_layout = new QVBoxLayout(this);
    page_layout->addWidget(top_widget);
    page_layout->addWidget(right_widget, 1);
}

void MonitorMainWindow::initTopWidget()
{
    // 最上面有两个部分
    top_widget = new QWidget(this);
    QHBoxLayout* top_layout = new QHBoxLayout(top_widget);
    top_layout->setContentsMargins(20, 20, 20, 20);
    top_layout->setSpacing(4);
    // 1.简述内容
    QIcon monitor_logo(":/monitor.png");
    QPixmap pixels = monitor_logo.pixmap(QSize(20, 20));
    QLabel* title_icon = new QLabel(this);
    title_icon->setPixmap(pixels);
    QLabel* title_label = new QLabel("监控主页面", top_widget);
    title_label->setStyleSheet("font-size: 24px; font-weight: bold;");

    // 2.展示实时时间
    QLabel* time_label = new QLabel(this);
    auto refresh_time = [time_label]{
        const auto now = QDateTime::currentDateTime();
        const QLocale chinese(QLocale::Chinese, QLocale::China);
        time_label->setText(chinese.toString(now, "yyyy-MM-dd HH:mm:ss"));
    };
    refresh_time();
    auto* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, time_label, refresh_time);
    timer->start(1000);

    top_layout->addWidget(title_icon, 0, Qt::AlignVCenter);
    top_layout->addWidget(title_label, 0, Qt::AlignVCenter);
    top_layout->addStretch();
    top_layout->addWidget(time_label, 0, Qt::AlignVCenter);
}

void MonitorMainWindow::initRightWidget()
{

}
