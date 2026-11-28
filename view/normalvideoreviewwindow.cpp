#include "normalvideoreviewwindow.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QStackedLayout>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QLabel>
#include <QDateEdit>
#include <QComboBox>
#include <QTimeEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QSlider>
#include <QDebug>
#include <QPixmap>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QFileInfo>
#include <QUrl>
#include <QDate>
#include <QTime>


NormalVideoReviewWindow::NormalVideoReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(10);
    page_layout->addWidget(top_and_under.initTopWidget("普通视频回看"));

    auto* tabs = initDoubleButton();
    page_layout->addWidget(tabs);
    auto* video_page = new QWidget(this);
    auto* image_page = new QWidget(this);

    auto* body_row = new QHBoxLayout(video_page);
    body_row->setContentsMargins(0, 0, 0, 0);
    body_row->addWidget(initSelectVideoListWidget());
    body_row->addWidget(initPlayerWidget(), 1);

    auto* body_image_row = new QHBoxLayout(image_page);
    body_image_row->setContentsMargins(0, 0, 0, 0);
    body_image_row->addWidget(initSelectImageListWidget());
    body_image_row->addWidget(initPreviewImageWidget(), 1);

    auto* body_stack = new QStackedLayout;
    body_stack->addWidget(video_page);  // 0: 视频筛选
    body_stack->addWidget(image_page);    // 1: 图片预览
    page_layout->addLayout(body_stack, 1);

    connect(tabs, &QTabBar::currentChanged, body_stack, &QStackedLayout::setCurrentIndex);
    body_stack->setCurrentIndex(tabs->currentIndex());

    page_layout->addWidget(top_and_under.initUnderWidget());
    initFloatingCaptureButton();
    connect(body_stack, &QStackedLayout::currentChanged, this, [this](int index){
        if(index == 0){
            capture_button->raise();
        }
    });
    image_detail = new ImageDetailWidget(this);
    body_stack->addWidget(image_detail);
    connect(this, &NormalVideoReviewWindow::thumbnailCliecked, this, [this, body_stack](const QString& channel_name, const QString& capture_time, const QString& image_path){
        image_detail->setImageInfo(channel_name, capture_time, image_path);
        body_stack->setCurrentWidget(image_detail);
    });
    connect(image_detail, &ImageDetailWidget::backRequested, this, [body_stack, image_page]{
        body_stack->setCurrentWidget(image_page);
    });
    connect(image_detail, &ImageDetailWidget::findReleventVideo, this, [this, body_stack, video_page, tabs](const QString& time_detail, const QString& source_detail){
        // 更换页面
        body_stack->setCurrentWidget(video_page);
        // tab 也要同步更换
        tabs->setCurrentIndex(0);
        emit requestReleventVideo(time_detail, source_detail);
    });
}

void NormalVideoReviewWindow::initFloatingCaptureButton()
{
    capture_button = new FloatingCaptureButton(this);
    capture_button->setFixedSize(44, 44);
    capture_button->setIcon(QIcon(":/image.png"));
    capture_button->setIconSize(QSize(20, 20));
    capture_button->setToolTip("截取当前画面");
    capture_button->setAccessibleName("截取当前画面");
    capture_button->setStyleSheet(
        "QPushButton { background-color: #223341; "
        "border: 1px solid #5684A3; border-radius: 22px; }");

    capture_button->move(320, 150);
    capture_button->raise();
}

QWidget *NormalVideoReviewWindow::initSelectVideoListWidget()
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
    connect(search_button, &QPushButton::clicked, select_video, [this, date_edit, start_time, end_time]{
        emit requestVideoList(date_edit->date(), video_channel_box->currentData().toInt(), start_time->time(), end_time->time());
    });
    // 展示记录的列表
    video_record_list = new QListWidget(select_video);
    video_record_list->setIconSize(QSize(36, 28));
    video_record_list->setStyleSheet("QListWidget { background: transparent; border: 0; color: #E6EDF3; }"
                               "QListWidget::item:selected { background: #223341; border-radius: 6px; }");
    video_count_label = new QLabel("0条", select_video);

    // 录像列表
    auto* list_header = new QHBoxLayout;
    list_header->addWidget(new QLabel("录像列表", select_video));
    list_header->addStretch();
    list_header->addWidget(video_count_label);
    select_layout->addLayout(list_header);
    select_layout->addWidget(video_record_list, 1);
    connect(video_record_list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item){
        const QString video_path = item->data(Qt::UserRole).toString();
        playRelatedVideo(video_path, QVariant(0));
    });

    return select_video;
}

QWidget *NormalVideoReviewWindow::initPlayerWidget()
{
    auto* player_panel = new QFrame(this);
    player_panel->setObjectName("ReviewPlayer");
    auto* player_layout = new QVBoxLayout(player_panel);
    player_layout->setContentsMargins(12, 12, 12, 12);
    player_layout->setSpacing(8);
    // 创建上方的播放画面
    player = new QMediaPlayer(player_panel);
    connect(player, &QMediaPlayer::seekableChanged, this, &NormalVideoReviewWindow::playWhenSeekable);
    auto* video_widget = new QVideoWidget(player_panel);
    video_widget->setObjectName("ReviewScreen");
    player_layout->addWidget(video_widget, 1);
    player->setVideoOutput(video_widget);
    player->setSource(QUrl::fromLocalFile(QFileInfo("video/test-video.mp4").absoluteFilePath()));
    // 创建时间和进度条
    auto* progress_layout = new QHBoxLayout;
    auto* progress_slider = new QSlider(Qt::Horizontal, player_panel);
    progress_slider->setRange(0, 0);
    auto* current_time_label = new QLabel("00:00", player_panel);
    auto* total_time_label = new QLabel("00:00", player_panel);
    progress_layout->addWidget(current_time_label);
    progress_layout->addWidget(progress_slider, 1);
    progress_layout->addWidget(total_time_label);
    player_layout->addLayout(progress_layout);
    auto format_time = [](qint64 milli_second){
        const qint64 seconds = milli_second/1000;
        return QString("%1:%2").arg(seconds / 60, 2, 10, QChar('0')).arg(seconds % 60, 2, 10, QChar('0'));
    };
    connect(player, &QMediaPlayer::durationChanged, player_panel, [progress_slider ,total_time_label, format_time](qint64 duration){
        progress_slider->setMaximum(static_cast<int>(duration));
        total_time_label->setText(format_time(duration));
    });
    connect(player, &QMediaPlayer::positionChanged, player_panel, [progress_slider, current_time_label, format_time](qint64 position){
        if(!progress_slider->isSliderDown()){
            progress_slider->setValue(static_cast<int>(position));
        }
        current_time_label->setText(format_time(position));
    });
    connect(progress_slider, &QSlider::sliderReleased, player_panel, [this, progress_slider]{
        if(player->isSeekable()){
            player->setPosition(progress_slider->sliderPosition());
        }
    });
    // 播放停止和倍速
    auto* control_layout = new QHBoxLayout;
    auto* play_button = new QPushButton("播放", player_panel);
    auto* pause_button = new QPushButton("暂停", player_panel);
    control_layout->addWidget(play_button);
    control_layout->addWidget(pause_button);
    connect(play_button, &QPushButton::clicked, player, &QMediaPlayer::play);
    connect(pause_button, &QPushButton::clicked, player, &QMediaPlayer::pause);
    auto* speed_box = new QComboBox(player_panel);
    speed_box->addItem("1×", 1.0);
    speed_box->addItem("2×", 2.0);
    speed_box->addItem("3×", 3.0);
    speed_box->addItem("4×", 4.0);
    connect(speed_box, &QComboBox::currentIndexChanged, player_panel, [this, speed_box](int index){
        if(index >= 0){
            const qreal rate = speed_box->itemData(index).toDouble();
            player->setPlaybackRate(rate);
        }
    });
    control_layout->addWidget(speed_box);
    control_layout->addStretch();
    player_layout->addLayout(control_layout);
    return player_panel;
}

QWidget *NormalVideoReviewWindow::initPreviewImageWidget()
{
    auto* image_panel = new QFrame(this);
    auto* thumb_nail_grid = new QGridLayout(image_panel);
    thumb_nail_grid->setContentsMargins(0, 0, 0, 0);
    thumb_nail_grid->setSpacing(10);

    const QStringList channels{
        "大厅入口",
        "地下车库",
        "仓库通道"
    };
    const QStringList times{
        "2026-11-27 16:41:08", "16:38:00", "16:34:15",
        "16:29:02", "16:26:00", "16:20:44",
        "16:16:00", "16:09:12", "16:04:06"
    };
    for(int i = 0; i < 3; ++i){
        thumb_nail_grid->setRowStretch(i, 1);
        thumb_nail_grid->setColumnStretch(i, 1);
    }
    for(int i = 0; i < times.size(); ++i){
        const QString image_path = i == 0 ? "Picture/bus.jpg" : "icons/image.png";
        auto* card = createThumbnailCard(image_panel, channels[i%3], times[i], image_path);
        thumb_nail_grid->addWidget(card, i/3, i%3);
    }

    return image_panel;
}

QTabBar* NormalVideoReviewWindow::initDoubleButton()
{
    tabs = new QTabBar(this);
    tabs->setExpanding(false);
    tabs->setDrawBase(false);
    // 添加标签
    tabs->addTab("视频回看");
    tabs->addTab("图片预览");
    tabs->setCurrentIndex(0);
    tabs->setStyleSheet(
        "QTabBar::tab {"
        "    background: transparent;"
        "    color: #AAB6C2;"
        "    padding: 8px 12px;"
        "    border: none;"
        "    border-bottom: 2px solid transparent;"
        "}"
        "QTabBar::tab:selected {"
        "    color: #A7D6FC;"
        "    border-bottom: 2px solid #78B7E1;"
        "}");

    return tabs;
}

QWidget *NormalVideoReviewWindow::initSelectImageListWidget()
{
    auto* select_video = new QFrame(this);
    select_video->setObjectName("SelectVideo");
    select_video->setMaximumWidth(224);
    auto* select_layout = new QVBoxLayout(select_video);
    select_layout->setContentsMargins(12, 12, 12, 12);
    select_layout->setSpacing(8);
    // 设置装饰，并且把它添加到布局中
    auto* select_label = new QLabel("照片预览", select_video);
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
    auto* channel_box = new QComboBox(select_video);
    channel_box->addItems({
        "全部通道",
        "CH01",
        "CH02",
        "CH03",
        "CH04"
    });
    select_layout->addWidget(channel_box);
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
    // 展示记录的列表
    auto* record_list = new QListWidget(select_video);
    record_list->setIconSize(QSize(36, 28));
    record_list->setStyleSheet("QListWidget { background: transparent; border: 0; color: #E6EDF3; }"
                               "QListWidget::item:selected { background: #223341; border-radius: 6px; }");
    // 补充记录条数
    auto* first_record = new QListWidgetItem(QIcon(":/video.png"), "16:41 – 16:42\n大厅入口 · 侦测", record_list);
    first_record->setSizeHint(QSize(0, 46));
    auto* second_record = new QListWidgetItem(QIcon(":/video.png"), "16:38 – 16:39\n地下车库", record_list);
    second_record->setSizeHint(QSize(0, 46));
    // 录像列表
    auto* list_header = new QHBoxLayout;
    list_header->addWidget(new QLabel("照片列表", select_video));
    list_header->addStretch();
    list_header->addWidget(new QLabel(QString("%1 条").arg(record_list->count()), select_video));
    select_layout->addLayout(list_header);
    select_layout->addWidget(record_list, 1);
    record_list->setCurrentRow(0);

    return select_video;
}

QWidget *NormalVideoReviewWindow::createThumbnailCard(QWidget *parent, const QString &channel_name, const QString &capture_time, const QString& image_path)
{
    auto* card = new QFrame(parent);
    card->setObjectName("ThumbnailCard");
    // 进行布局
    auto* card_layout = new QVBoxLayout(card);
    card_layout->setContentsMargins(8, 8, 8, 8);
    card_layout->setSpacing(4);
    // 作出预览
    auto* preview = new QPushButton(card);
    preview->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    preview->setObjectName("thumbnailPreview");
    preview->setMinimumHeight(56);
    preview->setIcon(QIcon(":/image.png"));
    preview->setIconSize(QSize(28, 28));
    connect(preview, &QPushButton::clicked, this, [this, channel_name, capture_time, image_path]{
        emit thumbnailCliecked(channel_name, capture_time, image_path);
    });
    // 放入布局
    card_layout->addWidget(preview, 1);
    card_layout->addWidget(new QLabel(channel_name, card));
    auto* time = new QLabel(capture_time, card);
    time->setObjectName("thumbnailTime");
    card_layout->addWidget(time);

    return card;
}

void NormalVideoReviewWindow::playRelatedVideo(const QString &video_path, const QVariant &position)
{
    bool ok = false;
    const qint64 position_ms = position.toLongLong(&ok);
    const QFileInfo file(video_path);
    if(!ok || position_ms < 0 || !file.isFile()){
        qDebug() << "录像路径或抓拍位置无效" << video_path << position;
        return;
    }
    pending_position_ms = position_ms;
    // 检查录像文件是否存在
    const QUrl source = QUrl::fromLocalFile(file.absoluteFilePath());
    if(player->source() == source){
        playWhenSeekable();
    }else{
        // 如果换了新录像，就重新开始设置并加载
        player->setSource(source);
    }
}

void NormalVideoReviewWindow::showVideoList(const QVariantList &rows)
{
    // 先刷新一次
    video_record_list->clear();
    // 填入
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        const QString start = row.value("start_time").toDateTime().toString("HH:mm");
        const QString end = row.value("end_time").toDateTime().toString("HH:mm");
        const QString text = QString("%1 - %2\n通道 %3").arg(start, end).arg(row.value("channel_id").toInt());
        // 绘制
        auto* item = new QListWidgetItem(QIcon(":/video.png"), text, video_record_list);
        item->setSizeHint(QSize(0, 46));
        item->setData(Qt::UserRole, row.value("video_path"));
    }
    video_count_label->setText(QString("%1 条").arg(video_record_list->count()));
}

void NormalVideoReviewWindow::showChannels(const QVariantList &rows)
{
    video_channel_box->clear();
    video_channel_box->addItem("全部通道", 0);
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        video_channel_box->addItem(row.value("channel_name").toString(), row.value("channel_id").toInt());
    }
}

// 实现跳转
void NormalVideoReviewWindow::playWhenSeekable()
{
    if (!player->isSeekable() || pending_position_ms < 0) {
        return;
    }
    const qint64 target = pending_position_ms;
    pending_position_ms = -1;
    player->setPosition(target);
    player->play();
}
