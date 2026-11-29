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
#include <QPixmap>

ImageDetailWidget::ImageDetailWidget(QWidget *parent)
    : QWidget{parent}
{
    auto* image_page = new QVBoxLayout(this);
    image_page->setContentsMargins(0, 0, 0, 0);
    image_page->setSpacing(10);
    auto* body_row = new QHBoxLayout;
    body_row->setSpacing(10);
    body_row->addWidget(initMessageListWidget());
    body_row->addWidget(initPreviewImageWidget(), 1);
    image_page->addLayout(body_row, 1);
    connect(back_button, &QPushButton::clicked, this, &ImageDetailWidget::backRequested);
    connect(view_video, &QPushButton::clicked, this, [this]{
        // 发送到
        emit findReleventVideo(about_time_detail, about_source_detail);
    });
}

QWidget *ImageDetailWidget::initMessageListWidget()
{
    auto* image_message = new QFrame(this);
    image_message->setObjectName("imageMessage");
    auto* message_layout = new QVBoxLayout(image_message);
    message_layout->setContentsMargins(12, 12, 12, 12);
    message_layout->setSpacing(8);
    // 设置装饰，并且把它添加到布局中
    auto* message_label = new QLabel("图片信息", image_message);
    message_label->setObjectName("sectionTitle");
    message_layout->addWidget(message_label);
    // 显示来源
    auto* source_title = new QLabel("来源", image_message);
    const QString field_style = "font-size: 12px; color: #AAB6C2;";
    source_title->setStyleSheet(field_style);
    source_detail = new QLabel(image_message);
    message_layout->addWidget(source_title);
    message_layout->addWidget(source_detail);
    // 拍摄时间
    auto* time_label = new QLabel("拍摄时间", image_message);
    time_label->setStyleSheet(field_style);
    time_detail = new QLabel(image_message);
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
    view_video = new QPushButton("查看对应视频", image_message);
    view_video->setObjectName("primaryButton");
    button_layout->addWidget(view_video);
    back_button = new QPushButton("返回");
    button_layout->addWidget(back_button);
    message_layout->addLayout(button_layout);

    return image_message;
}

QWidget *ImageDetailWidget::initPreviewImageWidget()
{
    auto* image_frame = new QFrame(this);
    image_frame->setObjectName("imageDetail");
    // 创建布局
    auto* preview_layout = new QVBoxLayout(image_frame);
    preview_layout->setContentsMargins(8, 8, 8, 8);
    preview_layout->setSpacing(6);
    // 标题
    image_label = new QLabel("大图预览", image_frame);
    image_label->setObjectName("imagePreviewScreen");
    image_label->setAlignment(Qt::AlignCenter);
    preview_layout->addWidget(image_label, 1);
    // 建立底部栏
    auto* tool_row = new QHBoxLayout;
    auto add_tool_button = [image_frame, tool_row](const QString& icon_path, const QString& label){
        auto* button = new QPushButton(QIcon(icon_path), QString(), image_frame);
        button->setObjectName("previewToolButton");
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

void ImageDetailWidget::setImageInfo(const QString &channel_name, const QString &capture_time, const QString& image_path)
{
    about_source_detail = channel_name;
    about_time_detail = capture_time;
    source_detail->setText(channel_name);
    time_detail->setText(capture_time);
    const QPixmap sample(image_path);
    if(sample.isNull()){
        image_label->setText("图片加载失败");
        return;
    }
    image_label->setPixmap(sample.scaled(640, 360, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
