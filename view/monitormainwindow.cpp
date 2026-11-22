#include "monitormainwindow.h"
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <opencv2/videoio.hpp>
#include "camerapreview.h"

MonitorMainWindow::MonitorMainWindow(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    this->initBottomWidget();

    QVBoxLayout* page_layout = new QVBoxLayout(this);
    page_layout->addWidget(top_widget);
    page_layout->addWidget(bottom_widget, 1);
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

void MonitorMainWindow::initBottomWidget()
{
    bottom_widget = new QWidget(this);
    QVBoxLayout* bottom_layout = new QVBoxLayout(bottom_widget);
    QHBoxLayout* monitor_row = new QHBoxLayout;
    bottom_layout->addLayout(monitor_row, 1);
    // 划分四个区域
    QGridLayout* grid_layout = new QGridLayout;
    monitor_row->addLayout(grid_layout, 1);
    // 划分列表
    QLabel* channel_panel = new QLabel("通道列表", bottom_widget);
    channel_panel->setFixedWidth(190);
    channel_panel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    monitor_row->addWidget(channel_panel);

    // CH01：Mac 内置摄像头
    auto* preview_channel1 = new CameraPreview(bottom_widget);
    preview_channel1->setMinimumHeight(100);
    grid_layout->addWidget(preview_channel1, 0, 0);
    preview_channel1->startCamera(0);
    // CH02：iPhone 连续互通相机
    auto* preview_channel2 = new CameraPreview(bottom_widget);
    preview_channel2->setMinimumHeight(100);
    grid_layout->addWidget(preview_channel2, 0, 1);
    preview_channel2->startCamera(1);
    // CH03：
    auto* preview_channel3 = new CameraPreview(bottom_widget);
    preview_channel3->setMinimumHeight(100);
    grid_layout->addWidget(preview_channel3, 1, 0);
    // CH04：
    auto* preview_channel4 = new CameraPreview(bottom_widget);
    preview_channel4->setMinimumHeight(100);
    grid_layout->addWidget(preview_channel4, 1, 1);
}
