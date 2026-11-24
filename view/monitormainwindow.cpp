#include "monitormainwindow.h"
#include "floatingcapturebutton.h"
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QCheckBox>
#include <QSignalBlocker>


MonitorMainWindow::MonitorMainWindow(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    bottom_stack = new QStackedLayout;
    bottom_stack->addWidget(initBottomQuadWidget());    // index: 0, 四通道
    bottom_stack->addWidget(initBottomSingleWidget());  // index: 1, 单通道
    bottom_stack->setCurrentIndex(0);
    connect(bottom_stack, &QStackedLayout::currentChanged, this, &MonitorMainWindow::monitorLayoutChanged);

    QVBoxLayout* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(10);
    page_layout->addWidget(top_widget);
    page_layout->addLayout(bottom_stack, 1);

    initUnderWidget();
    page_layout->addWidget(under_widget);
    initFloatingCaptureButton();

    for (int channel_index = 0; channel_index < static_cast<int>(quad_previews.size()); ++channel_index) {
        quad_previews[channel_index]->startCamera(channel_index);
    }
}

void MonitorMainWindow::initTopWidget()
{
    // 最上面有两个部分
    top_widget = new QFrame(this);
    top_widget->setObjectName("monitorTopBar");
    QHBoxLayout* top_layout = new QHBoxLayout(top_widget);
    top_layout->setContentsMargins(14, 10, 14, 10);
    top_layout->setSpacing(8);
    // 1.简述内容
    QIcon monitor_logo(":/monitor.png");
    QPixmap pixels = monitor_logo.pixmap(QSize(20, 20));
    QLabel* title_icon = new QLabel(this);
    title_icon->setPixmap(pixels);
    QLabel* title_label = new QLabel("监控主页面", top_widget);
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
}

QWidget* MonitorMainWindow::initBottomSingleWidget()
{
    bottom_widget = new QWidget(this);
    QVBoxLayout* bottom_layout = new QVBoxLayout(bottom_widget);
    QHBoxLayout* monitor_row = new QHBoxLayout;
    monitor_row->setSpacing(10);
    bottom_layout->setContentsMargins(0, 0, 0, 0);
    bottom_layout->addLayout(monitor_row, 1);
    // 划分四个区域
    auto* grid_panel = new QFrame(bottom_widget);
    grid_panel->setObjectName("cameraGridPanel");
    auto* grid_layout = new QGridLayout(grid_panel);
    grid_layout->setContentsMargins(8, 8, 8, 8);
    grid_layout->setSpacing(8);
    monitor_row->addWidget(grid_panel, 1);
    // 创建面板容器
    auto* channel_panel = new QFrame(bottom_widget);
    channel_panel->setObjectName("channelPanel");
    channel_panel->setFixedWidth(190);
    // 设定样式
    // 设置垂直布局，子控件 spacing 为 6，margin 为 12
    auto* channel_layout = new QVBoxLayout(channel_panel);
    channel_layout->setContentsMargins(12, 12, 12, 12);
    channel_layout->setSpacing(6);
    // 设置 horizontal 标题栏
    // 通道 + 在线监控数
    auto* header_layout = new QHBoxLayout;
    header_layout->addWidget(new QLabel("通道", channel_panel));
    header_layout->addStretch();
    header_layout->addWidget(new QLabel("1/1 在线", channel_panel));
    // 将 header 放入到 channel 布局中
    channel_layout->addLayout(header_layout);
    // 加入父布局
    monitor_row->addWidget(channel_panel);
    channel_layout->addWidget(drawChannelRow(channel_panel, "iphone", "CH_01", true, true));
    channel_layout->addStretch(1);
    // 刻画单通道和四通道
    auto* mode_layout = new QHBoxLayout;
    auto* single_button = new QPushButton("单通道", channel_panel);
    auto* quad_button = new QPushButton("四通道", channel_panel);
    single_button->setIcon(QIcon(":/square.png"));
    quad_button->setIcon(QIcon(":/layout-grid.png"));
    single_button->setIconSize(QSize(16, 16));
    quad_button->setIconSize(QSize(16, 16));
    mode_layout->addWidget(single_button);
    mode_layout->addWidget(quad_button);
    // 添加移动侦测
    initButtonWidget(channel_layout);
    channel_layout->addLayout(mode_layout);
    connect(single_button, &QPushButton::clicked, this, &MonitorMainWindow::switch_to_channel1);
    connect(quad_button, &QPushButton::clicked, this, &MonitorMainWindow::switch_to_channel4);


    // CH01：Mac 内置摄像头
    single_preview = addCameraPreview(grid_layout, 0, 0);
    // 按照权重分配空间
    grid_layout->setRowStretch(0, 1);
    return bottom_widget;
}

void MonitorMainWindow::initUnderWidget()
{
    under_widget = new QFrame(this);
    under_widget->setObjectName("IOMessage");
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

void MonitorMainWindow::initButtonWidget(QVBoxLayout *channel_layout)
{
    auto* motion_check_box = new QCheckBox("移动侦测", channel_layout->parentWidget());
    motion_check_box->setObjectName("motionCheck");
    detection_switches.append(motion_check_box);
    connect(motion_check_box, &QCheckBox::toggled, this, [this](bool checked) {
        setDetectionChecked(checked);
        emit detectionRequested(checked);
    });
    channel_layout->addWidget(motion_check_box);
}

void MonitorMainWindow::setDetectionChecked(bool enabled)
{
    for (auto* check_box : detection_switches) {
        const QSignalBlocker blocker(check_box);
        check_box->setChecked(enabled);
    }
}

void MonitorMainWindow::initFloatingCaptureButton()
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
    connect(bottom_stack, &QStackedLayout::currentChanged, capture_button, &QWidget::raise);
}

QWidget* MonitorMainWindow::initBottomQuadWidget()
{
    bottom_widget = new QWidget(this);
    QVBoxLayout* bottom_layout = new QVBoxLayout(bottom_widget);
    bottom_layout->setContentsMargins(0, 0, 0, 0);
    QHBoxLayout* monitor_row = new QHBoxLayout;
    monitor_row->setSpacing(10);
    bottom_layout->addLayout(monitor_row, 1);
    // 划分四个区域
    auto* grid_panel = new QFrame(bottom_widget);
    grid_panel->setObjectName("cameraGridPanel");
    auto* grid_layout = new QGridLayout(grid_panel);
    grid_layout->setContentsMargins(8, 8, 8, 8);
    grid_layout->setSpacing(8);
    monitor_row->addWidget(grid_panel, 1);
    // 创建面板容器
    auto* channel_panel = new QFrame(bottom_widget);
    channel_panel->setObjectName("channelPanel");
    channel_panel->setFixedWidth(190);
    // 设定样式
    // 设置垂直布局，子控件 spacing 为 6，margin 为 12
    channel_layout = new QVBoxLayout(channel_panel);
    channel_layout->setContentsMargins(12, 12, 12, 12);
    channel_layout->setSpacing(6);
    // 设置 horizontal 标题栏
    // 通道 + 在线监控数
    auto* header_layout = new QHBoxLayout;
    header_layout->addWidget(new QLabel("通道", channel_panel));
    header_layout->addStretch();
    header_layout->addWidget(new QLabel("2/4 在线", channel_panel));
    // 将 header 放入到 channel 布局中
    channel_layout->addLayout(header_layout);
    // 加入父布局
    monitor_row->addWidget(channel_panel);
    channel_layout->addWidget(drawChannelRow(channel_panel, "iphone", "CH_01", true, true));
    channel_layout->addWidget(drawChannelRow(channel_panel, "iphone", "CH_02", true, false));
    channel_layout->addWidget(drawChannelRow(channel_panel, "NULL", "CH_03", false, false));
    channel_layout->addWidget(drawChannelRow(channel_panel, "NULL", "CH_04", false, false));
    channel_layout->addStretch(1);
    // 刻画单通道和四通道
    auto* mode_layout = new QHBoxLayout;
    auto* single_button = new QPushButton("单通道", channel_panel);
    auto* quad_button = new QPushButton("四通道", channel_panel);
    single_button->setIcon(QIcon(":/square.png"));
    quad_button->setIcon(QIcon(":/layout-grid.png"));
    single_button->setIconSize(QSize(16, 16));
    quad_button->setIconSize(QSize(16, 16));
    mode_layout->addWidget(single_button);
    mode_layout->addWidget(quad_button);
    initButtonWidget(channel_layout);
    channel_layout->addLayout(mode_layout);


    for (int channel_index = 0; channel_index < static_cast<int>(quad_previews.size()); ++channel_index) {
        auto* preview = addCameraPreview(grid_layout, channel_index / 2, channel_index % 2);
        quad_previews[channel_index] = preview;
        connect(preview, &CameraPreview::rawFrameCapture, this, [this, channel_index](const cv::Mat& frame) {
            if (channel_index == 0 || bottom_stack->currentIndex() == 0) {
                emit channelFrameCaptured(channel_index, frame);
            }
        });
        if (channel_index == 0) {
            connect(preview, &CameraPreview::statusChanged, this, [this](const QString& message) {
                single_preview->showStatus(message);
            });
        }
    }
    // 按照权重分配空间
    grid_layout->setRowStretch(0, 1);
    grid_layout->setRowStretch(1, 1);
    grid_layout->setColumnStretch(0, 1);
    grid_layout->setColumnStretch(1, 1);
    connect(single_button, &QPushButton::clicked, this, &MonitorMainWindow::switch_to_channel1);
    connect(quad_button, &QPushButton::clicked, this, &MonitorMainWindow::switch_to_channel4);
    return bottom_widget;
}

QFrame* MonitorMainWindow::drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected)
{
    auto* channel_row = new QFrame(channel_panel);

    if (selected) {
        channel_row->setObjectName("selectedChannelRow");
    }

    auto* row_layout = new QHBoxLayout(channel_row);
    row_layout->setContentsMargins(8, 8, 8, 8);

    auto* icon_label = new QLabel(channel_row);
    icon_label->setPixmap(QIcon(":/video.png").pixmap(16, 16));
    row_layout->addWidget(icon_label);

    auto* text_layout = new QVBoxLayout;
    text_layout->setSpacing(2);
    text_layout->addWidget(new QLabel(name, channel_row));
    auto* number_label = new QLabel(channel_number, channel_row);
    number_label->setObjectName("secondaryText");
    text_layout->addWidget(number_label);
    row_layout->addLayout(text_layout, 1);

    auto* status_label = new QLabel(QStringLiteral("●"), channel_row);
    status_label->setStyleSheet(online ? "color: #8AD5AE;" : "color: #8C99A6;");
    row_layout->addWidget(status_label);

    return channel_row;
}

CameraPreview *MonitorMainWindow::addCameraPreview(QGridLayout *grid_layout, int row, int column)
{
    auto* preview_channel = new CameraPreview(bottom_widget);
    preview_channel->setMinimumHeight(100);
    grid_layout->addWidget(preview_channel, row, column);
    return preview_channel;
}

void MonitorMainWindow::showChannelFrame(int channel_index, const QImage &image)
{
    if (bottom_stack->currentIndex() == 0) {
        quad_previews.at(channel_index)->showFrame(image);
    } else if (channel_index == 0) {
        single_preview->showFrame(image);
    }
}

void MonitorMainWindow::switch_to_channel1()
{
    bottom_stack->setCurrentIndex(1);
}

void MonitorMainWindow::switch_to_channel4()
{
    bottom_stack->setCurrentIndex(0);
}
