#include "settingwindow.h"
#include <QComboBox>
#include <QGridLayout>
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
#include <QLineEdit>
#include <QSpinBox>
#include <QMessageBox>

SettingWindow::SettingWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(8);
    page_layout->addWidget(top_and_under.initTopWidget("设置"));
    page_layout->addWidget(initStorageWidget(), 1);
    page_layout->addWidget(initChannelWidget(), 1);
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
    storage_layout->addWidget(CreateDirectoryRow("视频保存目录",  "/smart_monitor/record"));
    storage_layout->addWidget(CreateDirectoryRow("图片保存目录", "/smart_monitor/record"));
    storage_layout->addWidget(new QLabel("采集时间间隔（秒）", panel));
    auto* interval = new QSpinBox(panel);
    interval->setRange(1, 3600);
    interval->setValue(30);
    interval->setFixedWidth(120);
    storage_layout->addWidget(interval, 0, Qt::AlignLeft);
    return panel;
}

QWidget *SettingWindow::CreateDirectoryRow(const QString &title, const QString &example_path)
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
    input_layout->addWidget(path_edit, 1);
    input_layout->addWidget(new QPushButton("浏览", row));
    row_layout->addLayout(input_layout);
    return row;
}

QWidget *SettingWindow::initChannelWidget()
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
    channel_layout->addWidget(createChannelRow("CH 01", "大厅入口", "USB Camera A"));
    channel_layout->addWidget(createChannelRow("CH 02", "地下车库", "USB Camera B"));
    channel_layout->addWidget(createChannelRow("CH 03", "仓库通道", "USB Camera C"));
    channel_layout->addWidget(createChannelRow("CH 04", "园区围栏", "未绑定"));

    return panel;
}

QWidget *SettingWindow::createChannelRow(const QString &channel_id, const QString &display_name, const QString &device_name)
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
    auto* name_edit = new QLineEdit(display_name, row);
    grid->addWidget(name_edit, 1, 1);
    // 设备容器
    auto* device_box = new QComboBox(row);
    device_box->addItems({
        "未绑定",
        "USB Camera A",
        "USB Camera B",
        "USB Camera C"
    });
    device_box->setCurrentText(device_name);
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
            // 调用实际保存函数，想用 emit 发送信号的形式
            QMessageBox::information(this, "演示", "保存成功");
        }
    });
    connect(clear, &QPushButton::clicked, this, [this]{
        const auto answer = QMessageBox::question(this, "确认保存", "要清除所有配置吗?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if(answer == QMessageBox::Yes){
            // 调用实际保存函数，想用 emit 发送信号的形式
            QMessageBox::information(this, "演示", "清楚成功");
        }
    });
    return button_panel;
}
