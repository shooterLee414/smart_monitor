#include "movingdetectvideoreviewwindow.h"
#include "floatingcapturebutton.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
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
    list_header->addWidget(new QLabel("录像列表", select_video));
    list_header->addStretch();
    list_header->addWidget(new QLabel(QString("%1 条").arg(record_list->count()), select_video));
    select_layout->addLayout(list_header);
    select_layout->addWidget(record_list, 1);
    record_list->setCurrentRow(0);

    return select_video;
}

QWidget *MovingDetectVideoReviewWindow::initPlayerWidget()
{
    auto* player_panel = new QFrame(this);
    player_panel->setObjectName("ReviewPlayer");
    auto* player_layout = new QVBoxLayout(player_panel);
    player_layout->setContentsMargins(12, 12, 12, 12);
    player_layout->setSpacing(8);
    // 创建上方的播放画面
    auto* screen = new QLabel("选择录像后播放", player_panel);
    screen->setObjectName("ReviewScreen");
    screen->setAlignment(Qt::AlignCenter);
    player_layout->addWidget(screen, 1);
    // 创建时间和进度条
    auto* progress_layout = new QHBoxLayout;
    auto* progress_slider = new QSlider(Qt::Horizontal, player_panel);
    progress_slider->setRange(0, 60);
    progress_layout->addWidget(new QLabel("00:00", player_panel));
    progress_layout->addWidget(progress_slider, 1);
    progress_layout->addWidget(new QLabel("01:00", player_panel));
    player_layout->addLayout(progress_layout);
    // 播放停止和倍速
    auto* control_layout = new QHBoxLayout;
    control_layout->addWidget(new QPushButton("播放", player_panel));
    control_layout->addWidget(new QPushButton("暂停", player_panel));
    auto* speed_box = new QComboBox(player_panel);
    speed_box->addItems({
        "1×",
        "2×",
        "3×",
        "4×"
    });
    control_layout->addWidget(speed_box);
    control_layout->addStretch();
    player_layout->addLayout(control_layout);
    return player_panel;
}
