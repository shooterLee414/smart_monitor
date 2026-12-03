#include "settingwindow.h"
#include <QSet>

SettingWindow::SettingWindow(const QList<QCameraDevice>& cameras, QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(8);
    page_layout->addWidget(top_and_under.initTopWidget("设置"));
    page_layout->addWidget(initStorageWidget(), 1);
    page_layout->addWidget(initChannelWidget(cameras), 1);
    page_layout->addWidget(initButtonWidget());
    page_layout->addWidget(top_and_under.initUnderWidget());
}

QWidget *SettingWindow::initStorageWidget()
{
    auto* panel = new QFrame(this);
    panel->setObjectName("storagePanel");
    // 布局
    auto* storage_layout = new QVBoxLayout(panel);
    storage_layout->setContentsMargins(12, 8, 12, 8);
    storage_layout->setSpacing(6);
    // 绘制
    auto* title = new QLabel("存储和采集", panel);
    title->setObjectName("sectionTitle");
    storage_layout->addWidget(title);

    storage_layout->addWidget(CreateDirectoryRow("视频保存目录",  "/smart_monitor/record", video_dir_path));
    storage_layout->addWidget(CreateDirectoryRow("图片保存目录", "/smart_monitor/record", picture_dir_path));
    auto* interval_label = new QLabel("人体检测采样间隔（秒）", panel);
    interval_spin = new QDoubleSpinBox(panel);
    interval_spin->setDecimals(3);
    interval_spin->setRange(min_detection_interval_ms / 1000.0, max_detection_interval_ms / 1000.0);
    interval_spin->setSingleStep(0.1);
    interval_spin->setValue(default_detection_interval_ms / 1000.0);
    interval_spin->setFixedWidth(120);
    interval_label->setBuddy(interval_spin);
    storage_layout->addWidget(interval_label);
    storage_layout->addWidget(interval_spin, 0, Qt::AlignLeft);
    // 空位通道补充视频
    storage_layout->addWidget(new QLabel("空通道补位视频", panel));
    auto* video_layout = new QHBoxLayout;
    fallback_video_edit = new QLineEdit(panel);
    fallback_video_edit->setReadOnly(true);
    fallback_video_edit->setPlaceholderText("请选择本地视频");

    auto* browse_video = new QPushButton("浏览", panel);
    auto* clear_video = new QPushButton("清除", panel);

    video_layout->addWidget(fallback_video_edit, 1);
    video_layout->addWidget(browse_video);
    video_layout->addWidget(clear_video);
    storage_layout->addLayout(video_layout);

    connect(browse_video, &QPushButton::clicked, this, [this]{
        const QString path = QFileDialog::getOpenFileName(
            this, "选择空通道补位视频", QString(),
            "视频文件 (*.mp4 *.mov *.m4v);;所有文件 (*)");

        if (!path.isEmpty()){
            fallback_video_edit->setText(path);
        }
    });
    connect(clear_video, &QPushButton::clicked, fallback_video_edit, &QLineEdit::clear);
    return panel;
}

QWidget *SettingWindow::CreateDirectoryRow(const QString &title, const QString &example_path, QLineEdit*& out_edit)
{
    auto* row = new QWidget;
    // 标题和输入框分开
    auto* row_layout = new QVBoxLayout(row);
    row_layout->setContentsMargins(0, 0, 0, 0);
    row_layout->setSpacing(4);
    row_layout->addWidget(new QLabel(title, row));
    // 输入框和按钮
    auto* input_layout = new QHBoxLayout;
    auto* path_edit = new QLineEdit(row);
    // 输出为空的时候使用演示路径
    path_edit->setPlaceholderText(example_path);
    out_edit = path_edit;
    input_layout->addWidget(path_edit, 1);
    auto* seen = new QPushButton("浏览", row);
    input_layout->addWidget(seen);
    row_layout->addLayout(input_layout);
    connect(seen, &QPushButton::clicked, this, [this, title, path_edit]{
        const QString dir = QFileDialog::getExistingDirectory(this, QStringLiteral("选择%1").arg(title), path_edit->text());
        if(!dir.isEmpty()){
            path_edit->setText(dir);
        }
    });
    return row;
}

QWidget *SettingWindow::initChannelWidget(const QList<QCameraDevice>& cameras)
{
    auto* panel = new QFrame(this);
    panel->setObjectName("channelSettingsPanel");
    // 刻画
    auto* channel_layout = new QVBoxLayout(panel);
    channel_layout->setContentsMargins(12, 7, 12, 7);
    channel_layout->setSpacing(4);
    // 布局
    auto* title = new QLabel("摄像头通道", panel);
    title->setObjectName("sectionTitle");
    channel_layout->addWidget(title);
    // mock
    channel_layout->addWidget(createChannelRow(0, "CH 01", "请输入", cameras));
    channel_layout->addWidget(createChannelRow(1, "CH 02", "请输入", cameras));
    channel_layout->addWidget(createChannelRow(2, "CH 03", "请输入", cameras));
    channel_layout->addWidget(createChannelRow(3, "CH 04", "请输入", cameras));

    return panel;
}

QWidget *SettingWindow::createChannelRow(int channel_index, const QString &channel_id, const QString &display_name, const QList<QCameraDevice>& cameras)
{
    auto* row = new QWidget;
    auto* grid = new QGridLayout(row);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(4);
    // 开始画页面
    grid->addWidget(new QLabel("显示名称", row), 0, 1);
    grid->addWidget(new QLabel("绑定设备", row), 0, 2);
    grid->addWidget(new QLabel(channel_id, row), 1, 0);
    // 设备名称
    // 填入的备注可以保存
    auto* name_edit = new QLineEdit(row);
    name_edit->setPlaceholderText(display_name);
    channel_name_edits[channel_index] = name_edit;
    grid->addWidget(name_edit, 1, 1);
    // 设备容器
    auto* device_box = new QComboBox(row);
    device_box->addItem(QStringLiteral("自动分配"));
    channel_boxs[channel_index] = device_box;
    for(const QCameraDevice& camera : cameras){
        device_box->addItem(camera.description(), camera.id());
    }
    grid->addWidget(device_box, 1, 2);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(2, 1);
    return row;
}

QWidget *SettingWindow::initButtonWidget()
{
    auto* button_panel = new QFrame(this);
    button_panel->setObjectName("buttonPanel");
    auto* button_layout = new QHBoxLayout(button_panel);
    button_layout->setContentsMargins(10, 5, 10, 5);
    auto* save = new QPushButton("保存设置", button_panel);
    save->setObjectName("primaryButton");
    auto* clear = new QPushButton("清空设置");
    button_layout->addWidget(save);
    button_layout->addWidget(clear);
    button_layout->addStretch(1);

    connect(save, &QPushButton::clicked, this, [this]{
        const auto answer = QMessageBox::question(this, "确认保存", "要保存本次修改的配置吗?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if(answer == QMessageBox::Yes){
            // 存下当前的配置内容
            QJsonObject channels;
            // 当然也包括备注
            QJsonObject display_names;
            // 用于查重
            QSet<QByteArray> used_ids;
            for(int index = 0; index < 4; ++index){
                QComboBox* box = channel_boxs[index];
                const QByteArray device_id = box->currentData().toByteArray();
                // 开始准备写入 Json
                if(!device_id.isEmpty()){
                    // 写入 Json，按照通道来进行传递
                    if(used_ids.contains(device_id)){
                        QMessageBox::warning(this, QStringLiteral("设备重复"), QStringLiteral("同一台摄像头只能绑定到一个通道，请重新选择"));
                        return;
                    }
                    used_ids.insert(device_id);
                    channels.insert(QStringLiteral("CH_0%1").arg(index + 1), QString::fromLatin1(device_id.toBase64()));
                }
                const QString name = channel_name_edits[index]->text().trimmed();
                if(!name.isEmpty()){
                    const QString key = QStringLiteral("CH_0%1").arg(index+1);
                    display_names.insert(key, name);
                }
            }
            // 调用实际保存函数，想用 emit 发送信号的形式
            // 开始进行保存
            channels.insert(QStringLiteral("displayNames"), display_names);
            channels.insert(QStringLiteral("fallbackVideoPath"), fallback_video_edit->text());
            const QString video_dir = video_dir_path->text().trimmed();
            const QString picture_dir = picture_dir_path->text().trimmed();
            if ((!video_dir.isEmpty() && !QDir().mkpath(video_dir)) ||
                (!picture_dir.isEmpty() && !QDir().mkpath(picture_dir))) {
                QMessageBox::warning(this, "目录无效", "无法创建所选保存目录，请重新选择");
                return;
            }
            channels.insert(QStringLiteral("videoSaveDir"), video_dir);
            channels.insert(QStringLiteral("pictureSaveDir"), picture_dir);
            channels.insert(QStringLiteral("detectionIntervalMs"), qRound(interval_spin->value() * 1000));
            // 重写保存配置函数，换一个位置
            if (!saveChannelConfig(channels)) {
                return;
            }
            emit channelConfigSaved();
            emit refreshMonitorWindow(true);
            QMessageBox::information(this, "保存设置", "通道配置已保存");
        }
    });
    connect(clear, &QPushButton::clicked, this, [this]{
        const auto answer = QMessageBox::question(this, "确认清除", "要清空摄像头绑定和通道备注吗？", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if(answer == QMessageBox::Yes){
            // 先把原来的配置全部还原
            QJsonObject empty_config;
            if(!saveChannelConfig(empty_config)){
                return;
            }
            std::array<QByteArray, 4> empty_bindings{};
            QStringList empty_names;
            restoreChannelBindings(empty_bindings, empty_names);
            // 刷新
            emit refreshMonitorWindow(true);
            restoreStorageSettings(QString(), QString(), default_detection_interval_ms);
            QMessageBox::information(this, "清空设置", "通道配置已清空");
        }
    });
    return button_panel;
}

void SettingWindow::setFallbackVideoPath(const QString &path)
{
    fallback_video_edit->setText(path);
}

void SettingWindow::setVideoSaveDirectory(const QString &directory)
{
    video_dir_path->setText(directory);
}

void SettingWindow::setPictureSaveDirectory(const QString &directory)
{
    picture_dir_path->setText(directory);
}

void SettingWindow::restoreStorageSettings(const QString &video_dir, const QString &picture_dir, int detection_interval_ms)
{
    setVideoSaveDirectory(video_dir);
    setPictureSaveDirectory(picture_dir);
    interval_spin->setValue(detection_interval_ms / 1000.0);
}

bool SettingWindow::saveChannelConfig(const QJsonObject &channels)
{
    const QByteArray json = QJsonDocument(channels).toJson();
    // 若是第一次保存，配置目录可能不存在
    const QString config_dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if(config_dir.isEmpty() || !QDir().mkpath(config_dir)){
        QMessageBox::warning(this, "保存失败", "无法创建此配置目录");
        return false;
    }
    // 可以准备打开
    const QString file_path = QDir(config_dir).filePath("channels.json");
    QSaveFile file(file_path);
    // 判断是否可以打开
    if(!file.open(QIODevice::WriteOnly)){
        QMessageBox::warning(this, "无法打开配置文件", file.errorString());
        return false;
    }
    // 判断写入是否可行
    if(file.write(json) != json.size()){
        QMessageBox::warning(this, "无法写入配置文件", file.errorString());
        return false;
    }
    // 无法替换配置文件
    if(!file.commit()){
        QMessageBox::warning(this, "无法替换配置文件", file.errorString());
        return false;
    }
    qDebug().noquote() << "配置已保存到: " << file_path;
    return true;
}

void SettingWindow::restoreChannelBindings(const std::array<QByteArray, 4> &bindings, const QStringList& display_names)
{
    for(int index = 0; index < 4; ++index){
        channel_name_edits[index]->setText(display_names.value(index));
        QComboBox* box = channel_boxs[index];
        const QByteArray& device_id = bindings[index];
        if(device_id.isEmpty()){
            box->setCurrentIndex(0);
            continue;
        }
        // 选项
        int option_index = box->findData(device_id);
        if(option_index == -1){
            box->addItem(QStringLiteral("已绑定设备（未连接）"), device_id);
            option_index = box->count()-1;
        }
        box->setCurrentIndex(option_index);
    }
    fallback_video_edit->clear();
}
