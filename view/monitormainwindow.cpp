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
#include <QMessageBox>
#include <array>
#include <QStyle>
#include "controller/recordingcontroller.h"



MonitorMainWindow::MonitorMainWindow(const std::array<QCameraDevice, 4>& channel_devices, RecordingController* recording_control, QWidget *parent, DetectionWorker* worker)
    : QWidget{parent}, current_devices(channel_devices), detection_worker(worker)
{
    bottom_stack = new QStackedLayout;
    bottom_stack->addWidget(initBottomQuadWidget(channel_devices, recording_control));    // index: 0, 四通道
    bottom_stack->addWidget(initBottomSingleWidget(channel_devices));  // index: 1, 单通道
    bottom_stack->setCurrentIndex(0);

    QVBoxLayout* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(10);
    page_layout->addWidget(top_and_under.initTopWidget("监控主页面"));
    page_layout->addLayout(bottom_stack, 1);

    page_layout->addWidget(top_and_under.initUnderWidget());
    initFloatingCaptureButton();
    selectChannel(0);
}

QWidget* MonitorMainWindow::initBottomSingleWidget(const std::array<QCameraDevice, 4>& channel_devices)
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
    // mock 数据
    auto* header_layout = new QHBoxLayout;
    header_layout->addWidget(new QLabel("通道", channel_panel));
    header_layout->addStretch();
    const QString name = channel_devices[0].isNull() ? "未分配" : channel_devices[0].description();
    const QString channel = QStringLiteral("CH_01");
    const bool has_camera = !channel_devices[0].isNull();
    header_layout->addWidget(new QLabel(has_camera ? "1/1 在线" : "0/1在线", channel_panel));
    // 将 header 放入到 channel 布局中
    channel_layout->addLayout(header_layout);
    // 加入父布局
    monitor_row->addWidget(channel_panel);
    auto* single = drawChannelRow(channel_panel, name, channel, has_camera, true, single_name_label);
    // 找到样式
    single_channel_label = single->findChild<QLabel*>(QStringLiteral("secondaryText"));
    channel_layout->addWidget(single);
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

void MonitorMainWindow::initButtonWidget(QVBoxLayout *channel_layout)
{
    motion_check_box = new QCheckBox("移动侦测", channel_layout->parentWidget());
    motion_check_box->setObjectName("motionCheck");
    connect(motion_check_box, &QCheckBox::toggled, this, [this](bool checked){
        emit detectionRequested(checked);
    });
    channel_layout->addWidget(motion_check_box);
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
    connect(capture_button, &QPushButton::clicked, this, [this]{
        const CameraPreview* preview = bottom_stack->currentIndex() == 1 ? single_preview : channel_previews[select_channel];
        emit snapshotRequested(preview->latestFrame(), select_channel + 1);
    });
}

QWidget* MonitorMainWindow::initBottomQuadWidget(const std::array<QCameraDevice, 4>& channel_devices, RecordingController* recording_control)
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
    // mock 数据
    auto* header_layout = new QHBoxLayout;
    header_layout->addWidget(new QLabel("通道", channel_panel));
    header_layout->addStretch();
    // 创建计数标签
    count = new QLabel(QStringLiteral("0/4在线"), channel_panel);
    header_layout->addWidget(count);
    // 将 header 放入到 channel 布局中
    channel_layout->addLayout(header_layout);
    // 加入父布局
    monitor_row->addWidget(channel_panel);
    for(int index = 0; index < 4; ++index){
        // 获取 name 和对应通道
        const QString name = channel_devices[index].isNull() ? "未分配" : channel_devices[index].description();
        const QString channel = QStringLiteral("CH_0%1").arg(index + 1);
        // 填入
        const bool has_camera = !channel_devices[index].isNull();
        auto* row = drawChannelRow(channel_panel, name, channel, has_camera, index == 0, quad_name_labels[index]);
        row->installEventFilter(this);
        for(QLabel* label : row->findChildren<QLabel*>()){
            label->setAttribute(Qt::WA_TransparentForMouseEvents);
        }
        channel_layout->addWidget(row);
    }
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
    // initButtonWidget(channel_layout);
    auto* quad_check_box = new QCheckBox("移动侦测", channel_panel);
    quad_check_box->setObjectName("motionCheck");
    channel_layout->addWidget(quad_check_box);
    channel_layout->addLayout(mode_layout);

    // 接入信号
    for (int index = 0; index < 4; ++index) {
        auto* preview = addCameraPreview(grid_layout, index / 2, index % 2);
        // 找到窗口
        channel_previews[index] = preview;
        auto* quad_control = new CameraController(preview);
        quad_controllers[index] = quad_control;
        quad_control->setDetectionWorker(detection_worker);
        connect(quad_check_box, &QCheckBox::toggled, quad_control, &CameraController::setDetectionEnabled);
        connect(quad_control, &CameraController::previewFrameReady, preview, &CameraPreview::showFrame);
        connect(preview, &CameraPreview::rawFrameCapture, quad_control, [this, quad_check_box, quad_control](const cv::Mat frame){
            if(bottom_stack->currentIndex() == 0 && quad_check_box->isChecked()){
                quad_control->processFrame(frame);
            }
        });
        connect(preview, &CameraPreview::doubleClicked, this, [this, index]{
            selectChannel(index);
        });
        connect(preview, &CameraPreview::rawFrameCapture, this, [this, index](const cv::Mat& frame){
            if(!channel_online[index]){
                channel_online[index] = true;
                updateQuadOnlineCount();
            }
            if(bottom_stack->currentIndex() == 1 && index == select_channel){
                emit singleFrameCapture(frame, index+1);
            }
        });
        connect(preview, &CameraPreview::localVideoFrameReady, this, [this, index, quad_check_box, quad_control](const QImage& image) {
            const int page = bottom_stack->currentIndex();
            const bool quad_detection = page == 0 && quad_check_box->isChecked();
            const bool selected_single = page == 1 && index == select_channel;
            if (!quad_detection && !selected_single) {
                return;
            }
            if (selected_single && !motion_check_box->isChecked()) {
                single_preview->showFrame(image);
                return;
            }
            QImage bgr_image = image.convertToFormat(QImage::Format_BGR888);
            const cv::Mat frame(bgr_image.height(), bgr_image.width(), CV_8UC3, bgr_image.bits(), bgr_image.bytesPerLine());
            if (quad_detection) {
                quad_control->processFrame(frame);
            } else {
                emit singleFrameCapture(frame.clone(), 0);
            }
        });

        const QCameraDevice& device = channel_devices[index];
        // 连接上录制方式
        connect(preview, &CameraPreview::cameraWorkerCreated, recording_control, [recording_control, index](CameraWorker* camera){
            recording_control->watchCamera(camera, index+1);
        });
        if (device.isNull()) {
            preview->showStatus(QStringLiteral("未分配"));
        } else {
            preview->startCamera(device);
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

QFrame* MonitorMainWindow::drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected, QLabel*& name_label)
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
    // 会写
    name_label = new QLabel(name, channel_row);
    name_label->setTextFormat(Qt::PlainText);
    text_layout->addWidget(name_label);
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

void MonitorMainWindow::showSingleFrame(const QImage &image)
{
    single_preview->showFrame(image);
}

void MonitorMainWindow::setChannelDisplayNames(const QStringList &display_names)
{
    for(int index = 0; index < 4; ++index){
        QString name = display_names.value(index);
        if(name.isEmpty()){
            if(current_devices[index].isNull()){
                name = QStringLiteral("未分配");
            }else{
                name = current_devices[index].description();
            }
        }
        quad_name_labels[index]->setText(name);
    }
    single_name_label->setText(quad_name_labels[select_channel]->text());
}

void MonitorMainWindow::selectChannel(int index)
{
    select_channel = index;
    // 根据这个选中的内容更换样式
    for(int i = 0; i < 4; ++i){
        QWidget* row = quad_name_labels[i]->parentWidget();
        if(i == select_channel){
            row->setObjectName(QStringLiteral("selectedChannelRow"));
        }else{
            row->setObjectName(QString());
        }
        row->style()->unpolish(row);
        row->style()->polish(row);
        row->update();
        channel_previews[i]->setSelected(i == select_channel);
    }
}

void MonitorMainWindow::setDetectionInterval(int milliseconds)
{
    for (auto* controller : quad_controllers) {
        controller->setDetectionInterval(milliseconds);
    }
}

void MonitorMainWindow::setFallbackVideoPath(const QString &path)
{
    const QFileInfo video_file(path);
    for(int index = 0; index < 4; ++index){
        if(!current_devices[index].isNull()){
            continue;
        }
        CameraPreview* preview = channel_previews[index];
        if(video_file.isFile()){
            preview->playLocalVideo(QUrl::fromLocalFile(video_file.absoluteFilePath()));
        }else{
            preview->stopLocalVideo();
            if(path.isEmpty()){
                preview->showStatus(QStringLiteral("未分配"));
            }else{
                preview->showStatus(QStringLiteral("补位视频文件不存早"));
            }
        }
    }
    if (!video_file.isFile() && current_devices[select_channel].isNull()) {
        single_preview->showStatus(QStringLiteral("未分配"));
    }
}

void MonitorMainWindow::updateQuadOnlineCount()
{
    int online_count = 0;
    for(bool online : channel_online){
        if(online){
            ++online_count;
        }
    }
    count->setText(QStringLiteral("%1/4在线").arg(online_count));
}

bool MonitorMainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type() == QEvent::MouseButtonPress){
        auto* mouse_event = static_cast<QMouseEvent*>(event);
        if(mouse_event->button() == Qt::LeftButton){
            for(int index = 0; index < 4; ++index){
                if(watched == quad_name_labels[index]->parentWidget()){
                    selectChannel(index);
                    return true;
                }
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

void MonitorMainWindow::applyChannelDevices(const std::array<QCameraDevice, 4> &devices)
{
    std::array<bool, 4> changed{};
    for(int index = 0; index < 4; ++index){
        changed[index] = current_devices[index].id() != devices[index].id();
        if(changed[index]){
            channel_online[index] = false;
            // 先暂停
            if (index == select_channel) {
                emit selectedCameraAboutToChange();
            }
            channel_previews[index]->stopCamera();
        }
    }
    if(changed[select_channel]){
        single_preview->showStatus(devices[select_channel].isNull() ? QStringLiteral("未分配") : QStringLiteral("等待摄像头接入..."));
    }
    // 遍历
    for(int index = 0; index < 4; ++index){
        if(!changed[index]){
            continue;
        }
        if(devices[index].isNull()){
            channel_previews[index]->showStatus(QStringLiteral("未分配"));
        }else{
            channel_previews[index]->startCamera(devices[index]);
        }
    }
    updateQuadOnlineCount();
    current_devices = devices;
}

void MonitorMainWindow::switch_to_channel1()
{
    bottom_stack->setCurrentIndex(1);
    single_name_label->setText(quad_name_labels[select_channel]->text());
    if(current_devices[select_channel].isNull()){
        single_preview->showStatus(QStringLiteral("未分配"));
    }else{
        single_preview->showStatus(QStringLiteral("等待摄像头画面..."));
    }
    single_channel_label->setText(QStringLiteral("CH_0%1").arg(select_channel + 1));
    emit detectionRequested(false);
    motion_check_box->setChecked(false);
    single_preview->setSelected(true);
}

void MonitorMainWindow::switch_to_channel4()
{
    bottom_stack->setCurrentIndex(0);
    emit detectionRequested(false);
    motion_check_box->setChecked(false);
}

void MonitorMainWindow::updateDiskStatus(double percent, bool is_low)
{
    top_and_under.updateDiskStatus(percent, is_low);
}
