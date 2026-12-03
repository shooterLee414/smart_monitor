#include "topandunder.h"
#include <QHBoxLayout>
#include <QStorageInfo>
#include <QApplication>
#include <QTimer>

TopAndUnder::TopAndUnder(QWidget *parent)
    : QWidget{parent}
{}

QWidget* TopAndUnder::initTopWidget(const QString& title)
{
    // 最上面有两个部分
    QWidget* top_widget = new QFrame(this);
    top_widget->setObjectName("monitorTopBar");
    QHBoxLayout* top_layout = new QHBoxLayout(top_widget);
    top_layout->setContentsMargins(14, 10, 14, 10);
    top_layout->setSpacing(8);
    // 1.简述内容
    QIcon monitor_logo(":/monitor.png");
    QPixmap pixels = monitor_logo.pixmap(QSize(20, 20));
    QLabel* title_icon = new QLabel(this);
    title_icon->setPixmap(pixels);
    QLabel* title_label = new QLabel(title, top_widget);
    title_label->setObjectName("pageTitle");

    // 2.展示实时时间
    QLabel* time_label = new QLabel(this);
    time_label->setObjectName("pageClock");
    auto refresh_time = [time_label]{
        const auto now = QDateTime::currentDateTime();
        const QLocale chinese(QLocale::Chinese, QLocale::China);
        time_label->setText(chinese.toString(now, "yyyy-MM-dd HH:mm:ss"));
        time_label->setAlignment(Qt::AlignCenter);
    };
    refresh_time();
    auto* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, time_label, refresh_time);
    timer->start(1000);

    top_layout->addWidget(title_icon, 0, Qt::AlignVCenter);
    top_layout->addWidget(title_label, 0, Qt::AlignVCenter);
    top_layout->addStretch();
    top_layout->addWidget(time_label, 0, Qt::AlignVCenter);
    return top_widget;
}

QWidget* TopAndUnder::initUnderWidget()
{
    QWidget* under_widget = new QFrame(this);
    under_widget->setObjectName("IOMessage");
    // 磁盘显示
    auto* under_layout = new QHBoxLayout(under_widget);
    under_layout->setContentsMargins(8, 8, 8, 8);
    under_layout->setSpacing(8);
    // 画出磁盘相关信息
    auto* io_icon = new QLabel(under_widget);
    io_icon->setPixmap(QIcon(":/hard-drive.png").pixmap(16, 16));
    io_label = new QLabel(under_widget);

    // 布局
    under_layout->addWidget(io_icon);
    under_layout->addWidget(io_label);
    under_layout->addStretch(1);
    return under_widget;
}

void TopAndUnder::updateDiskStatus(double percent, bool is_low)
{
    if(!io_label){
        return;
    }
    if(is_low){
        io_label->setText(QStringLiteral("硬盘空间低（剩余%1%）").arg(percent, 0, 'f', 1));
        io_label->setStyleSheet("color: #F87171; font-weight: bold;");
    }else{
        io_label->setText(QStringLiteral("本地磁盘剩余%1%").arg(percent, 0, 'f', 2));
        io_label->setStyleSheet(QString());
    }
}
