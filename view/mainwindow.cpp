#include "mainwindow.h"

#include <QDebug>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QSize>
#include <QVBoxLayout>
#include <QStyle>
#include <QFrame>
#include "controller/cameracontroller.h"
#include "controller/logcontroller.h"
#include "controller/storagecontroller.h"
#include "movingdetectvideoreviewwindow.h"
#include "logreviewwindow.h"
#include "settingwindow.h"
#include "loginwindow.h"
#include <QMessageBox>
#include "controller/videocontroller.h"
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDateTime>


MainWindow::MainWindow(QWidget *parent)
    : QWidget{parent}
{
    // 开始分线程，优化性能，让整个 worker 归后台管理
    auto* worker = new DetectionWorker;
    detection_worker = worker;
    worker->moveToThread(&detection_thread);
    // 把 YOLO 处理转移到后台线程
    connect(&detection_thread, &QThread::finished, worker, &QObject::deleteLater);
    detection_thread.start();
    qDebug() << "[界面线程]" << QThread::currentThread();
    QMetaObject::invokeMethod(worker, [worker] {
        const bool ready = worker->loadModel("models/yolo26n.onnx");
        qDebug() << "[后台加载 YOLO]" << QThread::currentThread()
                 << "加载成功：" << ready;
    }, Qt::QueuedConnection);

    setObjectName("applicationWindow");
    this->initLeftWidget();

    QFile sidebar_style(":/styles/sidebar.qss");
    if (sidebar_style.open(QIODevice::ReadOnly | QIODevice::Text)) {
        left_widget->setStyleSheet(QString::fromUtf8(sidebar_style.readAll()));
    } else {
        qWarning() << "无法加载侧栏样式：" << sidebar_style.errorString();
    }

    initRightWidget();
    auto* main_layout = new QHBoxLayout(this);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);
    main_layout->addWidget(left_widget);
    main_layout->addWidget(right_stack, 1);
    connect(this, &MainWindow::pageRequested, this, [this](int page_id){
        if(!whether_login && page_id != 0){
            QMessageBox::information(this, "提示", "请先登录");
            return;
        }
        right_stack->setCurrentIndex(page_id);
    });
    connect(right_stack, &QStackedWidget::currentChanged, this, &MainWindow::setActiveNavigate);
    setActiveNavigate(right_stack->currentIndex());

    connect(this, &MainWindow::accountRequested, this, [this]{
        auto* login_page = new LoginWindow(this);
        login_page->setGeometry(rect());
        // 登陆页关闭后释放
        login_page->setAttribute(Qt::WA_DeleteOnClose);
        // 在里面再处理返回的逻辑
        connect(login_page, &LoginWindow::backRequested, this, [this, login_page] {
            login_page->close();
            left_widget->show();
            right_stack->show();
        });
        connect(login_page, &LoginWindow::loginSucceed, this, [this](const QString& user_name, int user_id){
            login_name->setText(user_name);
            login_status->setText("已登录");
            login_head->setText("用户");
            active_user_id = user_id;
            log_control->recordOperation(active_user_id, "登录成功");
            whether_login = true;
            out_button->show();
        });
        // 没有接收到的话就处理登陆页继续展示
        left_widget->hide();
        right_stack->hide();
        login_page->show();
    });
    connect(out_button, &QPushButton::clicked, this, [this]{
        if (active_user_id > 0) {
            log_control->recordOperation(active_user_id, "退出登录");
        }
        active_user_id = 0;
        login_name->setText("游客");
        login_status->setText("未登录");
        login_head->setText("访客");
        whether_login = false;
        right_stack->setCurrentIndex(0);
        out_button->hide();
    });
}

MainWindow::~MainWindow()
{
    detection_thread.quit();
    detection_thread.wait();
}

void MainWindow::initLeftWidget()
{
    // 先定出 Widget
    left_widget = new QWidget(this);
    left_widget->setObjectName("sidebar");
    // 固定
    left_widget->setFixedWidth(240);
    // 开始创建整个布局逻辑
    // 先定出整体 Vertical 基调
    QVBoxLayout* left_layout = new QVBoxLayout(left_widget);
    left_layout->setContentsMargins(12, 16, 12, 12);
    left_layout->setSpacing(6);
    // 绘制应用名称
    QHBoxLayout* brand_layout = new QHBoxLayout;
    // 设置 Gap
    brand_layout->setSpacing(8);
    QLabel* brand_icon = new QLabel(left_widget);
    brand_icon->setObjectName("sidebarBrandIcon");
    brand_icon->setFixedSize(28, 28);
    brand_icon->setAlignment(Qt::AlignCenter);
    brand_icon->setPixmap(QIcon(":/scan-line.png").pixmap(QSize(20, 20)));
    // 作出应用名并设置样式
    QLabel* brand_title = new QLabel("智能监控系统", left_widget);
    brand_title->setObjectName("sidebarBrandTitle");
    // 将 icon 和应用名添加到 QHBoxLayout
    brand_layout->addWidget(brand_icon);
    brand_layout->addWidget(brand_title, 1);
    left_layout->addLayout(brand_layout);
    left_layout->addSpacing(12);

    // 下面五个导航栏
    navigate_group = new QButtonGroup(this);
    // lamda 表达式封装添加逻辑
    auto add_navigate_group = [&](int page_id, const QString& text, const QString& icon_path){
        auto* button = new QPushButton(QIcon(icon_path), text, left_widget);
        button->setIconSize(QSize(18, 18));
        button->setMinimumHeight(40);
        button->setProperty("navigation", true);
        left_layout->addWidget(button);
        navigate_group->addButton(button, page_id);
    };
    // 添加五个导航栏
    add_navigate_group(0, "监控主页面", ":/layout-grid.png");
    add_navigate_group(1, "普通视频回看", ":/clapperboard.png");
    add_navigate_group(2, "移动侦测回看", ":/scan-eye.png");
    add_navigate_group(3, "日志查看", ":/list-checks.png");
    add_navigate_group(4, "系统设置", ":/settings-2.png");
    left_layout->addStretch(1);

    // 添加登陆路口
    auto* login_card = new QFrame(left_widget);
    login_card->setObjectName("sidebarAccount");
    login_layout = new QHBoxLayout(login_card);
    login_layout->setContentsMargins(10, 8, 10, 8);
    login_layout->setSpacing(10);
    // 头像
    login_head = new QPushButton("访客", login_card);
    login_head->setObjectName("sidebarAvatar");
    login_head->setFixedSize(40, 40);
    login_head->setToolTip("登录");
    login_head->setAccessibleName("账号入口");
    // 名称和身份绘制
    auto* info_layout = new QVBoxLayout;
    info_layout->setSpacing(2);
    login_name = new QLabel("未登录", login_card);
    login_name->setObjectName("sidebarAccountName");
    login_status = new QLabel("游客", login_card);
    login_status->setObjectName("sidebarAccountRole");
    info_layout->addWidget(login_name);
    info_layout->addWidget(login_status);
    login_layout->addWidget(login_head, 0, Qt::AlignVCenter);
    login_layout->addLayout(info_layout, 1);
    left_layout->addWidget(login_card);
    connect(login_head, &QPushButton::clicked, this, &MainWindow::accountRequested);
    // 添加退出按钮
    out_button = new QPushButton("退出", login_card);
    login_layout->addWidget(out_button);
    out_button->hide();
    // 信号槽来连接
    connect(navigate_group, &QButtonGroup::idClicked, this, &MainWindow::pageRequested);  

}

void MainWindow::setActiveNavigate(int page_id)
{
    if (!navigate_group) {
        return;
    }
    for(auto* button : navigate_group->buttons()){
        bool is_active = navigate_group->id(button) == page_id;
        button->setProperty("active", is_active);
        button->style()->unpolish(button);
        button->style()->polish(button);
        button->update();
    }
}

void MainWindow::initRightWidget()
{
    right_stack = new QStackedWidget(this);
    right_stack->setObjectName("pageStack");
    auto* normal_video_review = new NormalVideoReviewWindow(right_stack);
    auto* video_control = new videoController(normal_video_review);
    auto* moving_video_review = new MovingDetectVideoReviewWindow(right_stack);
    auto* motion_control = new videoController(moving_video_review, true);
    // 把监控页单独放出来
    // 这里的话先去获取摄像头的队列
    auto* camera_control = new CameraController(this);
    camera_control->setDetectionWorker(detection_worker);
    // 获取摄像头变化的设备，热拔通知
    connect(camera_control, &CameraController::cameraInputsChanged, this, [camera_control](){
        const auto devices = camera_control->listCamera();
        qDebug() << "[摄像头变化] 设备数量：" << devices.size();
        for (const QCameraDevice& device : devices) {
            qDebug() << device.description() << device.id();
        }
     });
    const auto cameras = camera_control->listCamera();
    // 调用我的 json
    QStringList display_names;
    QString fallback_video_path;
    QString video_save_dir;
    int detection_interval_ms = 0;
    const auto channel_bindings = loadChannelBindings(display_names, fallback_video_path, video_save_dir,
                                                      picture_save_directory, detection_interval_ms);
    const auto channel_device = assignChannelDevices(cameras, channel_bindings);
    for(int index = 0; index < 4; ++index){
        const QString key = QStringLiteral("CH_0%1").arg(index + 1);
        if(channel_bindings[index].isEmpty()){
            qDebug() << key << "自动分配";
        }else{
            qDebug() << key << "手动绑定设备 ID " << channel_bindings[index];
        }
    }
    // 得到之后获取 name
    auto* recording_control = new RecordingController(this);
    const QString recording_dir = recording_control->setVideoSaveDirectory(video_save_dir);
    auto* storage_control = new StorageController(this);
    auto* monitor = new MonitorMainWindow(channel_device, recording_control, right_stack, detection_worker);
    auto* setting_page = new SettingWindow(cameras, right_stack);
    log_control = new LogController(this);
    auto* log_page = new LogReviewWindow(right_stack);
    setting_page->restoreChannelBindings(channel_bindings, display_names);
    setting_page->setFallbackVideoPath(fallback_video_path);
    setting_page->restoreStorageSettings(video_save_dir, picture_save_directory, detection_interval_ms);
    camera_control->setDetectionInterval(detection_interval_ms);
    monitor->setDetectionInterval(detection_interval_ms);
    monitor->setFallbackVideoPath(fallback_video_path);
    monitor->setChannelDisplayNames(display_names);
    right_stack->addWidget(monitor);    // 0
    right_stack->addWidget(normal_video_review);  // 1
    right_stack->addWidget(moving_video_review); //2
    right_stack->addWidget(log_page); //3
    right_stack->addWidget(setting_page); //4

    connect(monitor, &MonitorMainWindow::detectionRequested, camera_control, &CameraController::setDetectionEnabled);
    connect(monitor, &MonitorMainWindow::selectedCameraAboutToChange, camera_control, &CameraController::resetDetectionState);
    connect(monitor, &MonitorMainWindow::singleFrameCapture, camera_control, &CameraController::processFrame);
    connect(camera_control, &CameraController::personEntered, recording_control, &RecordingController::requestEventRecording);
    connect(camera_control, &CameraController::eventSnapshotReady, recording_control,
            [this, recording_control](int channel_number, const QImage& image, int shot_index) {
                recording_control->saveEventSnapshot(channel_number, image, shot_index, picture_save_directory);
            });
    connect(camera_control, &CameraController::previewFrameReady, monitor, &MonitorMainWindow::showSingleFrame);
    // 发送相关请求找到对应视频
    connect(normal_video_review, &NormalVideoReviewWindow::requestReleventVideo, video_control, &videoController::sendRequestSearchDatabase);
    connect(video_control, &videoController::succeedFindVideo, this, [this, normal_video_review, moving_video_review](const QString& video_path, const QVariant& position, int video_type){
        if(!whether_login){
            return;
        }
        if(video_type == 0){
            right_stack->setCurrentWidget(normal_video_review);
            normal_video_review->playRelatedVideo(video_path, position);
        }else if(video_type == 1){
            right_stack->setCurrentWidget(moving_video_review);
            moving_video_review->playRelatedVideo(video_path, position);
        }
    });
    // 这个处理视频发送的失败消息
    connect(video_control, &videoController::relatedVideoLookUpFailed, this, [this](const QString& message){
        QMessageBox::information(this, "查看对应视频", message);
    });
    // 查询出图片
    connect(video_control, &videoController::picturesReady, normal_video_review, &NormalVideoReviewWindow::showPictures);
    video_control->loadPictures();
    // 普通侦测列表刷新
    connect(normal_video_review, &NormalVideoReviewWindow::requestVideoList, video_control, &videoController::handVideoListRequest);
    connect(video_control, &videoController::videoListReady, normal_video_review, &NormalVideoReviewWindow::showVideoList);
    connect(video_control, &videoController::channelsReady, normal_video_review, &NormalVideoReviewWindow::showChannels);
    video_control->loadChannels();
    // 移动侦测列表刷新
    connect(moving_video_review, &MovingDetectVideoReviewWindow::requestVideoList, motion_control, &videoController::handVideoListRequest);
    connect(motion_control, &videoController::videoListReady, moving_video_review, &MovingDetectVideoReviewWindow::showVideoList);
    connect(motion_control, &videoController::channelsReady, moving_video_review, &MovingDetectVideoReviewWindow::showChannels);
    motion_control->loadChannels();
    // 图片筛选列表说心
    connect(normal_video_review, &NormalVideoReviewWindow::requestPictureList, video_control, &videoController::handPictureListRequest);
    // 刷新页面
    const auto refresh_monitor = [this, camera_control, monitor, recording_control, storage_control]{
        if (closing_recordings) {
            return;
        }
        const auto cameras = camera_control->listCamera();
        QStringList display_names;
        QString fallback_video_path;
        QString video_save_dir;
        int detection_interval_ms = 0;
        const auto bindings = loadChannelBindings(display_names, fallback_video_path, video_save_dir,
                                                  picture_save_directory, detection_interval_ms);
        camera_control->setDetectionInterval(detection_interval_ms);
        monitor->setDetectionInterval(detection_interval_ms);
        storage_control->startMonitor(recording_control->setVideoSaveDirectory(video_save_dir));
        const auto devices = assignChannelDevices(cameras, bindings);
        monitor->applyChannelDevices(devices);
        monitor->setFallbackVideoPath(fallback_video_path);
        monitor->setChannelDisplayNames(display_names);
    };
    connect(setting_page, &SettingWindow::refreshMonitorWindow, this, refresh_monitor);
    connect(setting_page, &SettingWindow::channelConfigSaved, this, [this] {
        if (active_user_id > 0) {
            log_control->recordOperation(active_user_id, "保存通道配置");
        }
    });
    connect(camera_control, &CameraController::cameraInputsChanged, this, refresh_monitor);
    connect(log_page, &LogReviewWindow::requestPlayEventVideo, this, [this, moving_video_review](const QString& video_path) {
        if (!whether_login) {
            return;
        }
        right_stack->setCurrentWidget(moving_video_review);
        moving_video_review->playRelatedVideo(video_path, QVariant(0));
    });
    connect(log_page, &LogReviewWindow::requestViewEventPictures, this, [this, video_control, normal_video_review](int event_id) {
        if (!whether_login) {
            return;
        }
        if (!video_control->loadEventPictures(event_id)) {
            QMessageBox::warning(this, "查看关联照片", "无法查询关联照片，请稍后重试。");
            return;
        }
        normal_video_review->openEventPictures(event_id);
        right_stack->setCurrentWidget(normal_video_review);
    });
    // 转发日志内容
    connect(log_control, &LogController::sendDetailLogs, log_page, &LogReviewWindow::receiveDetailLogs);
    connect(log_page, &LogReviewWindow::requestLogs, log_control, &LogController::loadLogs);
    connect(right_stack, &QStackedWidget::currentChanged, log_page, [this, log_page](int index) {
        if (right_stack->widget(index) == log_page) {
                log_page->requestCurrentLogs();
        }
    });
    connect(log_page, &LogReviewWindow::requestOperationLogs, log_control, &LogController::loadOperationLogs);
    connect(log_control, &LogController::sendOperationLogs, log_page, &LogReviewWindow::receiveOperationLogs);
    // 截取照片
    const auto save_snapshot = [this, video_control](const QImage& image, int channel_number,
                                                     const QDateTime& captured_at, int video_id, qint64 position_ms) {
        const QString name = video_id > 0
            ? QStringLiteral("回放_通道%1_%2.jpg").arg(channel_number).arg(captured_at.toString("yyyyMMddHHmmsszzz"))
            : QStringLiteral("手动_通道%1_%2.jpg").arg(channel_number).arg(captured_at.toString("yyyyMMddHHmmss"));
        QString initial_dir = picture_save_directory;
        if (initial_dir.isEmpty()) {
            const QDir pictures_dir(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation));
            const QString default_dir = pictures_dir.filePath(QStringLiteral("特征图片/手动"));
            initial_dir = QDir().mkpath(default_dir) ? default_dir : pictures_dir.absolutePath();
        } else {
            const QFileInfo destination(initial_dir);
            if (!destination.isDir() || !destination.isWritable()) {
                QMessageBox::warning(this, "抓拍失败", "设置中的图片保存目录不可写，请重新选择。");
                return;
            }
            initial_dir = destination.absoluteFilePath();
        }
        QFileDialog dialog(this, "保存抓拍", initial_dir, "JPEG 图片 (*.jpg *.jpeg)");
        dialog.setAcceptMode(QFileDialog::AcceptSave);
        dialog.setDefaultSuffix("jpg");
        dialog.setOption(QFileDialog::DontConfirmOverwrite);
        dialog.selectFile(QDir(initial_dir).filePath(name));
        if (dialog.exec() != QDialog::Accepted) {
            return;
        }

        const QString path = dialog.selectedFiles().value(0);
        if (!video_control->saveManualPicture(image, channel_number, captured_at, path, video_id, position_ms)) {
            QMessageBox::warning(this, "抓拍失败", "无法保存并登记图片。请检查文件名、保存位置或数据库连接。");
            return;
        }
        QMessageBox::information(this, "保存抓拍", "抓拍已保存，可在照片预览中按日期和通道查询。");
    };
    connect(monitor, &MonitorMainWindow::snapshotRequested, this, [this, save_snapshot](const QImage& image, int channel_number) {
        if (!whether_login) {
            QMessageBox::information(this, "提示", "请先登录");
            return;
        }
        if (image.isNull()) {
            QMessageBox::information(this, "提示", "当前通道还没有画面");
            return;
        }
        save_snapshot(image, channel_number, QDateTime::currentDateTime(), 0, -1);
    });
    const auto capture_playback = [this, video_control, save_snapshot](const QImage& image, const QString& video_path, qint64 position_ms) {
        if (!whether_login) {
            QMessageBox::information(this, "提示", "请先登录");
            return;
        }
        const QVariantMap source = video_control->findPlaybackSnapshotSource(video_path);
        const int video_id = source.value("video_id").toInt();
        const int channel_number = source.value("channel_number").toInt();
        const QDateTime start_at = source.value("start_time").toDateTime();
        if (video_id <= 0 || channel_number <= 0 || !start_at.isValid()) {
            QMessageBox::warning(this, "回放抓拍", "无法读取原录像信息，抓拍未保存。");
            return;
        }
        save_snapshot(image, channel_number, start_at.addMSecs(position_ms), video_id, position_ms);
    };
    connect(normal_video_review, &NormalVideoReviewWindow::playbackSnapshotRequested, this, capture_playback);
    connect(moving_video_review, &MovingDetectVideoReviewWindow::playbackSnapshotRequested, this, capture_playback);
    // 磁盘
    connect(storage_control, &StorageController::diskSpaceUpdated, monitor, &MonitorMainWindow::updateDiskStatus);
    connect(storage_control, &StorageController::lowDiskAlert, log_control, &LogController::recordSystemLog);
    connect(storage_control, &StorageController::diskSpaceUpdated, normal_video_review, &NormalVideoReviewWindow::updateDiskStatus);
    connect(storage_control, &StorageController::diskSpaceUpdated, moving_video_review, &MovingDetectVideoReviewWindow::updateDiskStatus);
    connect(storage_control, &StorageController::diskSpaceUpdated, log_page, &LogReviewWindow::updateDiskStatus);
    connect(storage_control, &StorageController::diskSpaceUpdated, setting_page, &SettingWindow::updateDiskStatus);
    storage_control->startMonitor(recording_dir);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if(closing_recordings){
        if(pending_recorders.isEmpty()){
            QWidget::closeEvent(event);
        }else{
            event->ignore();
        }
        return;
    }
    // 确认状态
    closing_recordings = true;
    const auto workers = findChildren<CameraWorker*>();
    if(workers.isEmpty()){
        QWidget::closeEvent(event);
        return;
    }
    // 忽略
    event->ignore();
    for(CameraWorker* worker : workers){
        pending_recorders.insert(worker);
        connect(worker, &CameraWorker::recordingStopped, this, [this, worker]{
            if(pending_recorders.remove(worker) && pending_recorders.isEmpty()){
                QTimer::singleShot(0, this, [this]{
                    close();
                });
            }
        });
    }
    for(CameraWorker* worker : workers){
        worker->finishRecordingForExit();
    }
}

std::array<QCameraDevice, 4> MainWindow::assignChannelDevices(const QList<QCameraDevice> &cameras, const std::array<QByteArray, 4> &bindings)
{
    // 先作出分配的容量
    std::array<QCameraDevice, 4> assigned{};
    // 初始化，记录已经分配过的 id
    QSet<QByteArray> user_ids;
    // 先给已经手动绑定的设备占位
    for(int index = 0; index < 4; ++index){
        // 取出想要绑定的 ID
        const QByteArray& wanted_id = bindings[index];
        if(wanted_id.isEmpty() || user_ids.contains(wanted_id)){    // 如果空了，或者已经绑定过了，那么这一轮就直接跳过了
            continue;
        }
        for(const QCameraDevice& camera : cameras){
            if(camera.id() == wanted_id){   // 判断 id 是不是制定的设备
                // 是的话，就丢入通道
                assigned[index] = camera;
                user_ids.insert(wanted_id);
                break;
            }
        }
    }
    // 然后已经配完了，那么如果还有剩下没有手动指定的呢
    // 检测空位自动放入
    int next_slot = 0;
    for(const QCameraDevice& camera : cameras){
        if(user_ids.contains(camera.id())){ // 检测是否使用过
            continue;
        }
        // 两个数据：这个通道此刻使用了什么摄像头；用户给这个通道指定了谁
        while(next_slot < 4 && (!assigned[next_slot].isNull() || !bindings[next_slot].isEmpty())){  // 如果当前通道已经被占用了，就一直往下走
            ++next_slot;
        }
        if(next_slot == 4){
            break;
        }
        assigned[next_slot] = camera;
        user_ids.insert(camera.id());
        ++next_slot;
    }
    return assigned;
}

std::array<QByteArray, 4> MainWindow::loadChannelBindings(QStringList& display_names, QString& fallback_video_path,
                                                       QString& video_save_dir, QString& picture_save_dir,
                                                       int& detection_interval_ms)
{
    std::array<QByteArray, 4> bindings{};
    fallback_video_path.clear();
    video_save_dir.clear();
    picture_save_dir.clear();
    display_names.clear();
    detection_interval_ms = SettingWindow::default_detection_interval_ms;
    // 先获取地址和 name
    const QString config_dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if(config_dir.isEmpty()){
        return bindings;
    }
    const QString file_path = QDir(config_dir).filePath("channels.json");
    // 进行绑定和查询
    QFile file(file_path);
    if(!file.exists()){
        return{};
    }
    if(!file.open(QIODevice::ReadOnly)){
        qDebug() << "无法读取通道配置" << file_path << file.errorString();
        return{};
    }
    // 排错
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    if(error.error != QJsonParseError::NoError || !document.isObject()){
        qDebug() << "通道配置不是有效的 JSON 对象" << file_path;
        return {};
    }
    const QJsonObject channels =  document.object();
    const QJsonObject names = channels.value("displayNames").toObject();
    fallback_video_path = channels.value(QStringLiteral("fallbackVideoPath")).toString();
    video_save_dir = channels.value(QStringLiteral("videoSaveDir")).toString();
    picture_save_dir = channels.value(QStringLiteral("pictureSaveDir")).toString();
    const int saved_interval_ms = channels.value(QStringLiteral("detectionIntervalMs")).toInt();
    if (saved_interval_ms >= SettingWindow::min_detection_interval_ms &&
        saved_interval_ms <= SettingWindow::max_detection_interval_ms) {
        detection_interval_ms = saved_interval_ms;
    }
    for(int index = 0; index < 4; ++index){
        const QString key = QStringLiteral("CH_0%1").arg(index + 1);
        const QString stored_id = channels.value(key).toString();
        bindings[index] = QByteArray::fromBase64(stored_id.toLatin1());
        display_names.append(names.value(key).toString());
    }
    return bindings;
}
