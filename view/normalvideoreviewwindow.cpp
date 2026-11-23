#include "normalvideoreviewwindow.h"
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <opencv2/videoio.hpp>
#include <QFrame>
#include <QPushButton>
#include <QButtonGroup>
#include <QApplication>
#include <QStorageInfo>
#include <QCheckBox>
#include <QLabel>
#include <QDateEdit>
#include <QComboBox>
#include <QTimeEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QSlider>




NormalVideoReviewWindow::NormalVideoReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    auto* page_layout = new QVBoxLayout(this);
    page_layout->addWidget(top_widget);

    auto* tabs = initDoubleButton();
    page_layout->addWidget(tabs);
    auto* video_page = new QWidget(this);

    auto* body_row = new QHBoxLayout(video_page);
    body_row->setContentsMargins(0, 0, 0, 0);
    body_row->addWidget(initSelectListWidget());
    body_row->addWidget(initPlayerWidget(), 1);

    auto* body_stack = new QStackedLayout;
    body_stack->addWidget(video_page);  // 0: 视频筛选
    body_stack->addWidget(initPreviewImageWIdget());    // 1: 图片预览
    page_layout->addLayout(body_stack, 1);

    connect(tabs, &QTabBar::currentChanged, body_stack, &QStackedLayout::setCurrentIndex);
    body_stack->setCurrentIndex(tabs->currentIndex());

    page_layout->addLayout(body_row, 1);
    initUnderWidget();
    page_layout->addWidget(under_widget);
    initFloatingCaptureButton();
}

void NormalVideoReviewWindow::initTopWidget()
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
    QLabel* title_label = new QLabel("普通视频回看", top_widget);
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

void NormalVideoReviewWindow::initUnderWidget()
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

void NormalVideoReviewWindow::initFloatingCaptureButton()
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

    capture_button->move(16, 100);
    capture_button->raise();
}

QWidget *NormalVideoReviewWindow::initSelectListWidget()
{
    auto* select_video = new QFrame(this);
    select_video->setObjectName("SelectVideo");
    select_video->setStyleSheet(
        "QFrame#SelectVideo {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        "QFrame#SelectVideo QLabel { color: #E6EDF3; }");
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

QWidget *NormalVideoReviewWindow::initPlayerWidget()
{
    auto* player_panel = new QFrame(this);
    player_panel->setObjectName("ReviewPlayer");
    player_panel->setStyleSheet(
        "QFrame#ReviewPlayer { background-color: #1C2127;"
        "border: 1px solid #303944; border-radius: 8px; }"
        "QFrame#ReviewPlayer QLabel { color: #E6EDF3; }"
        "QLabel#ReviewScreen { background-color: #151A20; border-radius: 6px; }");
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

QWidget *NormalVideoReviewWindow::initPreviewImageWIdget()
{
    auto* image_page = new QFrame(this);
    image_page->setObjectName("PreviewImage");
    image_page->setStyleSheet(
        "QFrame#PreviewImage { background-color: #1C2127;"
        "border: 1px solid #303944; border-radius: 8px; }"
        "QFrame#PreviewImage QLabel { color: #E6EDF3; }"
        "QLabel#PreviewImage { background-color: #151A20; border-radius: 6px; }");
    auto* image_layout = new QVBoxLayout(image_page);
    image_layout->setContentsMargins(0, 0, 0, 0);
    image_layout->setSpacing(10);
    // 横向筛选栏
    auto* filter_panel = new QFrame(image_page);
    auto* filter_row = new QHBoxLayout(filter_panel);
    // 日期选择
    auto* date_column = new QVBoxLayout;
    date_column->addWidget(new QLabel("日期", filter_panel));
    // 编辑
    auto* date_edit = new QDateEdit(QDate::currentDate(), filter_panel);
    date_edit->setDisplayFormat("yyyy/MM/dd");
    date_edit->setCalendarPopup(true);
    date_column->addWidget(date_edit);
    filter_row->addLayout(date_column);
    // 做适应并且创建两个按钮
    filter_row->addStretch(1);
    filter_row->addWidget(new QPushButton("导出选中", filter_panel), 0, Qt::AlignBottom);
    filter_row->addWidget(new QPushButton("删除选中", filter_panel), 0, Qt::AlignBottom);
    image_layout->addWidget(filter_panel);
    // 摆放不同的照片预览
    auto* thumb_nail_grid = new QGridLayout;
    thumb_nail_grid->setSpacing(10);
    image_layout->addLayout(thumb_nail_grid, 1);
    return image_page;
}

QTabBar* NormalVideoReviewWindow::initDoubleButton()
{
    auto* tabs = new QTabBar(this);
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
