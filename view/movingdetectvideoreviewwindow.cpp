#include "movingdetectvideoreviewwindow.h"


MovingDetectVideoReviewWindow::MovingDetectVideoReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(10);
    page_layout->addWidget(top_and_under.initTopWidget("移动侦测回看"));
    auto* video_page = new QWidget(this);
    auto* body_layout = new QHBoxLayout(video_page);
    body_layout->setContentsMargins(0, 0, 0, 0);
    body_layout->addWidget(initSelectVideoListWidget());
    body_layout->addWidget(initPlayerWidget(), 1);
    page_layout->addWidget(video_page);
    page_layout->addWidget(top_and_under.initUnderWidget());
    initFloatingCaptureButton();
}

void MovingDetectVideoReviewWindow::initFloatingCaptureButton()
{
    auto* capture_button = new FloatingCaptureButton(this);
    capture_button->setFixedSize(44, 44);
    capture_button->setIcon(QIcon(":/image.png"));
    capture_button->setIconSize(QSize(20, 20));
    capture_button->setToolTip("截取当前画面");
    capture_button->setAccessibleName("截取当前画面");
    capture_button->setStyleSheet(
        "QPushButton { background-color: #223341; "
        "border: 1px solid #5684A3; border-radius: 22px; }");

    capture_button->move(256, 82);
    capture_button->raise();
    connect(capture_button, &QPushButton::clicked, player_widget, &VideoPlayerWidget::captureSnapshot);
    connect(player_widget, &VideoPlayerWidget::snapshotReady, this, &MovingDetectVideoReviewWindow::playbackSnapshotRequested);
}

QWidget *MovingDetectVideoReviewWindow::initSelectVideoListWidget()
{
    auto* select_video = new QFrame(this);
    select_video->setObjectName("SelectVideo");
    select_video->setMaximumWidth(224);
    auto* select_layout = new QVBoxLayout(select_video);
    select_layout->setContentsMargins(12, 12, 12, 12);
    select_layout->setSpacing(8);
    // 设置装饰，并且把它添加到布局中
    auto* select_label = new QLabel("录像查询", select_video);
    select_label->setStyleSheet("font-weight: bold;");
    select_layout->addWidget(select_label);
    // 刻画日期
    select_layout->addWidget(new QLabel("日期", select_video));
    auto* date_edit = new QDateEdit(QDate::currentDate(), select_video);
    date_edit->setDisplayFormat("yyyy/MM/dd");
    date_edit->setCalendarPopup(true);
    select_layout->addWidget(date_edit);
    // 设置通道
    select_layout->addWidget(new QLabel("通道", select_video));
    video_channel_box = new QComboBox(select_video);
    video_channel_box->addItem("全部通道", 0);
    select_layout->addWidget(video_channel_box);
    // 设置开始和结束时间设置
    // 先设置 QLabel
    auto* time_layout = new QGridLayout;
    time_layout->addWidget(new QLabel("开始", select_video), 0, 0);
    time_layout->addWidget(new QLabel("结束", select_video), 0, 1);
    // 再设置 Time
    auto* start_time = new QTimeEdit(QTime(0, 0), select_video);
    auto* end_time = new QTimeEdit(QTime(23, 59), select_video);
    start_time->setDisplayFormat("HH:mm");
    end_time->setDisplayFormat("HH:mm");
    // 全部添加到布局
    time_layout->addWidget(start_time, 1, 0);
    time_layout->addWidget(end_time, 1, 1);
    time_layout->setColumnStretch(0, 1);
    time_layout->setColumnStretch(1, 1);
    select_layout->addLayout(time_layout);
    // 添加查询按钮
    auto* search_button = new QPushButton("查询", select_video);
    select_layout->addWidget(search_button);
    // 信号连接
    connect(search_button, &QPushButton::clicked, this, [this, date_edit, start_time, end_time]{
        emit requestVideoList(date_edit->date(), video_channel_box->currentData().toInt(), start_time->time(), end_time->time());
    });
    // 展示记录的列表
    video_record_list = new QListWidget(select_video);
    video_record_list->setIconSize(QSize(36, 28));
    video_record_list->setStyleSheet("QListWidget { background: transparent; border: 0; color: #E6EDF3; }"
                                     "QListWidget::item:selected { background: #223341; border-radius: 6px; }");
    // 录像列表
    auto* list_header = new QHBoxLayout;
    list_header->addWidget(new QLabel("录像列表", select_video));
    list_header->addStretch();
    video_count_label = new QLabel("0 条", select_video);
    list_header->addWidget(video_count_label);
    select_layout->addLayout(list_header);
    select_layout->addWidget(video_record_list, 1);
    // 单击会提前加载视频，等待用户点击播放
    connect(video_record_list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item){
        player_widget->setSource(item->data(Qt::UserRole).toString());
    });
    return select_video;
}

QWidget *MovingDetectVideoReviewWindow::initPlayerWidget()
{
    player_widget = new VideoPlayerWidget(this);
    return player_widget;
}

void MovingDetectVideoReviewWindow::showVideoList(const QVariantList &rows)
{
    // 先刷新一次
    video_record_list->clear();
    // 填入
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        const QString start = row.value("start_time").toDateTime().toString("HH:mm");
        const QString end = row.value("end_time").toDateTime().toString("HH:mm");
        const QString text = QString("%1 - %2\n通道 %3").arg(start, end).arg(row.value("channel_number").toInt());
        // 绘制
        auto* item = new QListWidgetItem(QIcon(":/video.png"), text, video_record_list);
        item->setSizeHint(QSize(0, 46));
        item->setData(Qt::UserRole, row.value("video_path"));
    }
    video_count_label->setText(QString("%1 条").arg(video_record_list->count()));
}

void MovingDetectVideoReviewWindow::showChannels(const QVariantList &rows)
{
    video_channel_box->clear();
    video_channel_box->addItem("全部通道", 0);
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        video_channel_box->addItem(row.value("channel_name").toString(), row.value("channel_id").toInt());
    }
}

void MovingDetectVideoReviewWindow::playRelatedVideo(const QString &video_path, const QVariant &position)
{
    player_widget->playFile(video_path, position);
}
