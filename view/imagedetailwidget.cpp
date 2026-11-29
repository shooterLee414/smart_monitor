#include "imagedetailwidget.h"
#include <QVariant>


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
        // 发送到具体的 id
        emit findReleventVideo(current_picture_id);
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
    picture_type_label = new QLabel(image_message);
    picture_type_label->setStyleSheet(
        "background-color: #3B2D20; color: #EAC794;"
        "border-radius: 4px; padding: 3px 6px;");
    message_layout->addWidget(picture_type_label, 0, Qt::AlignLeft);

    auto* video_position = new QLabel("录像位置", image_message);
    video_position->setStyleSheet(field_style);
    message_layout->addWidget(video_position);
    video_position_detail = new QLabel("—", image_message);
    message_layout->addWidget(video_position_detail);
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
    // 添加图片
    // 添加缩放逻辑
    scroll = new QScrollArea(image_frame);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->viewport()->setStyleSheet("background-color: #111923;");
    image_label->setStyleSheet("border: none;");
    scroll->setWidgetResizable(false);
    scroll->setAlignment(Qt::AlignCenter);
    scroll->setWidget(image_label);
    preview_layout->addWidget(scroll, 1);
    // 建立底部栏
    auto* tool_row = new QHBoxLayout;
    // 让这个 lamda 表达式创建按钮并且返回
    auto add_tool_button = [image_frame, tool_row](const QString& icon_path, const QString& label){
        auto* button = new QPushButton(QIcon(icon_path), QString(), image_frame);
        button->setObjectName("previewToolButton");
        button->setFixedSize(30, 30);
        button->setIconSize(QSize(16, 16));
        button->setToolTip(label);
        button->setAccessibleName(label);
        tool_row->addWidget(button);
        return button;
    };
    previous_picture_button = add_tool_button(":/chevron-left.png", "上一张");
    next_picture_button = add_tool_button(":/chevron-right.png", "下一张");
    tool_row->addStretch(1);
    connect(previous_picture_button, &QPushButton::clicked, this, [this]{
        emit pictureStepRequested(-1);
    });
    connect(next_picture_button, &QPushButton::clicked, this, [this]{
        emit pictureStepRequested(1);
    });
    setPictureNavigationEnabled(false, false);
    // 创建 minus 和 plus
    auto* minus_button = add_tool_button(":/minus.png", "缩小");
    zoom_label = new QLabel("100%", image_frame);
    tool_row->addWidget(zoom_label);
    auto* plus_button = add_tool_button(":/plus.png", "放大");
    // 接入两个按钮的处理逻辑来调整缩放的
    connect(minus_button, &QPushButton::clicked, this, [this]{
        setZoomPercent(zoom_percent - 10);
    });
    connect(plus_button, &QPushButton::clicked, this, [this]{
        setZoomPercent(zoom_percent + 10);
    });
    // 增加长按可以一直缩放的逻辑
    for(auto* button : {minus_button, plus_button}){
        button->setAutoRepeat(true);
        button->setAutoRepeatDelay(350);
        button->setAutoRepeatInterval(100);
    }

    preview_layout->addLayout(tool_row);
    return image_frame;

}

void ImageDetailWidget::setImageInfo(int picture_id, const QString &channel_name, const QString &capture_time, const QString& image_path, int video_type, const QVariant& video_position)
{
    QString text = "未关联录像";
    QString background = "#223341";
    QString foreground = "#AAB6C2";

    if (video_type == 1) {
        text = "● 异常抓拍";
        background = "#3B2D20";
        foreground = "#EAC794";
    } else if (video_type == 0) {
        text = "● 正常抓拍";
        background = "#1D382E";
        foreground = "#A7E0BB";
    }

    picture_type_label->setText(text);
    picture_type_label->setStyleSheet(QString("background-color: %1; color: %2; "
                                              "border-radius: 4px; padding: 3px 6px;").arg(background, foreground));
    current_picture_id = picture_id;
    about_source_detail = channel_name;
    about_time_detail = capture_time;
    source_detail->setText(channel_name);
    time_detail->setText(capture_time);
    video_position_detail->setText("—");
    bool position_ok = false;
    const qint64 position_ms = video_position.toLongLong(&position_ok);

    if (video_type >= 0 && !video_position.isNull() && position_ok && position_ms >= 0) {
        const qint64 seconds = position_ms / 1000;
        video_position_detail->setText(QString("%1:%2").arg(seconds / 60, 2, 10, QChar('0')).arg(seconds % 60, 2, 10, QChar('0')));
    }
    original_pixmap = QPixmap(image_path);
    QTimer::singleShot(0, this, [this]{
        setZoomPercent(100);
    });
}

void ImageDetailWidget::setZoomPercent(int percent)
{
    // 设置最小缩放和最大缩放值
    zoom_percent = qBound(50, percent, 200);
    zoom_label->setText(QString::number(zoom_percent) + "%");
    // 判断是否存在
    if(original_pixmap.isNull()){
        image_label->setText("图片加载失败");
    }else{
        const QSize target_size = scroll->maximumViewportSize() * (zoom_percent / 100.0);
        image_label->setPixmap(original_pixmap.scaled(target_size, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    image_label->adjustSize();
}

void ImageDetailWidget::setPictureNavigationEnabled(bool can_go_previous, bool can_go_next)
{
    previous_picture_button->setEnabled(can_go_previous);
    next_picture_button->setEnabled(can_go_next);
}
