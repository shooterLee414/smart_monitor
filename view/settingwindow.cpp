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

SettingWindow::SettingWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(12);
    this->initTopWidget();
    page_layout->addWidget(top_widget);
    page_layout->addWidget(initStorageWidget(), 1);
    page_layout->addWidget(initChannelWidget(), 1);
    page_layout->addWidget(initButtonWidget());
    this->initUnderWidget();
    page_layout->addWidget(under_widget);
}

void SettingWindow::initTopWidget()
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
    QLabel* title_label = new QLabel("设置", top_widget);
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

void SettingWindow::initUnderWidget()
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

QWidget *SettingWindow::initStorageWidget()
{
    auto* panel = new QFrame(this);
    panel->setObjectName("storagePanel");
    panel->setStyleSheet(
        "QFrame#storagePanel {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
    );
    // 布局
    auto* storage_layout = new QVBoxLayout(panel);
    storage_layout->setContentsMargins(12, 12, 12, 12);
    storage_layout->setSpacing(8);
    // 绘制
    auto* title = new QLabel("存储和采集", panel);
    title->setStyleSheet("font-size: 24px; font-weight: bold;");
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
    panel->setStyleSheet(
        "QFrame#channelSettingsPanel {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
    );
    // 刻画
    auto* channel_layout = new QVBoxLayout(panel);
    channel_layout->setContentsMargins(12, 12, 12, 12);
    channel_layout->setSpacing(8);
    // 布局
    auto* title = new QLabel("摄像头通道", panel);
    title->setStyleSheet("font-size: 24px; font-weight: bold;");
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
    button_panel->setStyleSheet(
        "QFrame#buttonPanel {"
        "    background-color: #1C2127;"
        "    border: 1px solid #303944;"
        "    border-radius: 8px;"
        "}"
        );
    auto* button_layout = new QHBoxLayout(button_panel);
    auto* save = new QPushButton("保存设置");
    auto* clear = new QPushButton("清空设置");
    button_layout->addWidget(save);
    button_layout->addWidget(clear);
    return button_panel;
}
