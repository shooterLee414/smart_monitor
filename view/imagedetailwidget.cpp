#include "imagedetailwidget.h"
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>


ImageDetailWidget::ImageDetailWidget(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    auto* image_page = new QVBoxLayout(this);
    image_page->addWidget(top_widget);
    auto* body_row = new QHBoxLayout;
    body_row->setSpacing(10);
    body_row->addWidget(initMessageListWidget());
    body_row->addWidget(initPreviewImageWidget(), 1);
    image_page->addLayout(body_row, 1);
    this->initUnderWidget();
    image_page->addWidget(under_widget);
}

void ImageDetailWidget::initUnderWidget()
{
    under_widget = new QFrame(this);
    under_widget->setObjectName("IOMessage");
    under_widget->setStyleSheet(
        "QFrame#IOMessage {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        "QFrame#IOMessage QLabel { color: #E6EDF3; }");
    // 磁盘显示
    auto* under_layout = new QHBoxLayout(under_widget);
    under_layout->setContentsMargins(8, 8, 8, 8);
    under_layout->setSpacing(8);
    // 画出磁盘相关信息
    auto* io_icon = new QLabel(under_widget);
    io_icon->setPixmap(QIcon(":/hard-drive.png").pixmap(16, 16));
    auto* io_label = new QLabel(under_widget);
    // 文档：https://doc.qt.io/qt-6/qstorageinfo.html
    // 找到程序所在的磁盘卷
    QStorageInfo storage(qApp->applicationDirPath());
    // 读取总容量
    const qint64 total_bytes = storage.bytesTotal();
    if (storage.isValid() && storage.isReady() && total_bytes > 0) {    // 如果可以计算
        // 计算剩余的百分比
        const double percent = 100.0 * storage.bytesAvailable() / total_bytes;
        // 把结果放进 QLabel
        io_label->setText(tr("本地磁盘剩余 %1%").arg(percent, 0, 'f', 2));
    }

    // 布局
    under_layout->addWidget(io_icon);
    under_layout->addWidget(io_label);
    under_layout->addStretch(1);
}

void ImageDetailWidget::initTopWidget()
{
    // 最上面有两个部分
    top_widget = new QFrame(this);
    top_widget->setObjectName("monitorTopBar");
    top_widget->setStyleSheet(
        "QFrame#monitorTopBar {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        "QFrame#monitorTopBar QLabel { color: #E6EDF3; }");
    QHBoxLayout* top_layout = new QHBoxLayout(top_widget);
    top_layout->setContentsMargins(20, 20, 20, 20);
    top_layout->setSpacing(4);
    // 1.简述内容
    QIcon monitor_logo(":/monitor.png");
    QPixmap pixels = monitor_logo.pixmap(QSize(20, 20));
    QLabel* title_icon = new QLabel(this);
    title_icon->setPixmap(pixels);
    QLabel* title_label = new QLabel("图片预览", top_widget);
    title_label->setStyleSheet("font-size: 24px; font-weight: bold;");

    // 2.展示实时时间
    QLabel* time_label = new QLabel(this);
    auto refresh_time = [time_label]{
        const auto now = QDateTime::currentDateTime();
        const QLocale chinese(QLocale::Chinese, QLocale::China);
        time_label->setText(chinese.toString(now, "yyyy-MM-dd HH:mm:ss"));
        time_label->setStyleSheet("font-size: 24px; font-weight: bold;");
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
}

QWidget *ImageDetailWidget::initMessageListWidget()
{
    auto* image_message = new QFrame(this);
    image_message->setObjectName("imageMessage");
    image_message->setStyleSheet(
        "QFrame#imageMessage {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        "QFrame#imageMessage QLabel { color: #E6EDF3; font-size: 14px; }");
    auto* message_layout = new QVBoxLayout(image_message);
    message_layout->setContentsMargins(12, 12, 12, 12);
    message_layout->setSpacing(8);
    // 设置装饰，并且把它添加到布局中
    auto* message_label = new QLabel("图片信息", image_message);
    message_label->setStyleSheet("font-size: 16px; font-weight: bold;");
    message_label->setStyleSheet("font-weight: bold;");
    message_layout->addWidget(message_label);
    // 显示来源
    auto* source_title = new QLabel("来源", image_message);
    const QString field_style = "font-size: 12px; color: #AAB6C2;";
    source_title->setStyleSheet(field_style);
    auto* source_detail = new QLabel("大厅入口", image_message);
    message_layout->addWidget(source_title);
    message_layout->addWidget(source_detail);
    // 拍摄时间
    auto* time_label = new QLabel("拍摄时间", image_message);
    time_label->setStyleSheet(field_style);
    auto* time_detail = new QLabel("2026-11-21 16:41:08", image_message);
    message_layout->addWidget(time_label);
    message_layout->addWidget(time_detail);
    // 类型
    auto* type = new QLabel("类型", image_message);
    type->setStyleSheet(field_style);
    message_layout->addWidget(type);
    auto* type_label = new QLabel("● 异常抓拍", image_message);
    type_label->setStyleSheet(
        "background-color: #3B2D20; color: #EAC794;"
        "border-radius: 4px; padding: 3px 6px;");
    message_layout->addWidget(type_label, 0, Qt::AlignLeft);

    auto* video_position = new QLabel("录像位置", image_message);
    video_position->setStyleSheet(field_style);
    message_layout->addWidget(video_position);
    message_layout->addWidget(new QLabel("00:12", image_message));
    message_layout->addStretch(1);

    auto* button_layout = new QHBoxLayout;
    button_layout->addWidget(new QPushButton("查看对应视频"));
    button_layout->addWidget(new QPushButton("返回"));
    message_layout->addLayout(button_layout);


    return image_message;
}

QWidget *ImageDetailWidget::initPreviewImageWidget()
{
    auto* image_frame = new QFrame(this);
    image_frame->setObjectName("imageDetail");
    image_frame->setStyleSheet(
        "QFrame#imageDetail {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        "QFrame#imageDetail QLabel { color: #E6EDF3; }");
    // 创建布局
    auto* preview_layout = new QVBoxLayout(image_frame);
    preview_layout->setContentsMargins(8, 8, 8, 8);
    preview_layout->setSpacing(6);
    // 标题
    auto* image_label = new QLabel("大图预览", image_frame);
    image_label->setAlignment(Qt::AlignCenter);
    image_label->setStyleSheet("background-color: #151A20; border-radius: 6px;");
    preview_layout->addWidget(image_label, 1);
    // 建立底部栏
    auto* tool_row = new QHBoxLayout;
    auto add_tool_button = [image_frame, tool_row](const QString& icon_path, const QString& label){
        auto* button = new QPushButton(QIcon(icon_path), QString(), image_frame);
        button->setFixedSize(30, 30);
        button->setIconSize(QSize(16, 16));
        button->setToolTip(label);
        button->setAccessibleName(label);
        tool_row->addWidget(button);
    };
    add_tool_button(":/chevron-left.png", "上一张");
    add_tool_button(":/chevron-right.png", "下一张");
    tool_row->addStretch(1);
    add_tool_button(":/minus.png", "缩小");
    tool_row->addWidget(new QLabel("100%", image_frame));
    add_tool_button(":/plus.png", "放大");

    preview_layout->addLayout(tool_row);
    return image_frame;

}
