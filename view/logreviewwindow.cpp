#include "logreviewwindow.h"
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
#include <QTableWidget>
#include <QHeaderView>

LogReviewWindow::LogReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    this->initTopWidget();
    auto* log_page = new QVBoxLayout(this);
    log_page->setContentsMargins(12, 12, 12, 12);
    log_page->setSpacing(8);
    log_page->addWidget(top_widget);
    auto* tabs = initDoubleButton();
    tabs->setCurrentIndex(1);
    log_page->addWidget(tabs, 0, Qt::AlignHCenter);
    log_page->addWidget(initEventLogWidget(), 1);
    this->initUnderWidget();
    log_page->addWidget(under_widget);
}

void LogReviewWindow::initTopWidget()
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
    QLabel* title_label = new QLabel("日志查看", top_widget);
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

void LogReviewWindow::initUnderWidget()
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

QTabBar *LogReviewWindow::initDoubleButton()
{
    auto* tabs = new QTabBar(this);
    tabs->setExpanding(false);
    tabs->setDrawBase(false);
    // 添加标签
    tabs->addTab("操作日志");
    tabs->addTab("异常日志");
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

QWidget *LogReviewWindow::initEventLogWidget()
{
    auto* panel = new QFrame(this);
    panel->setObjectName("eventLogPanel");
    auto* panel_layout = new QVBoxLayout(panel);
    panel_layout->setContentsMargins(12, 12, 12, 12);
    QWidget* filter_widget = initEventFilterWidget();
    panel_layout->addWidget(filter_widget);
    // 开始画表格
    auto* table = new QTableWidget(1, 6, panel);
    table->setHorizontalHeaderLabels({
        "事件编号",
        "触发时间",
        "通道",
        "事件类型",
        "关联图片",
        "操作"
    });
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(36);
    table->setWordWrap(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // mock 数据
    table->setItem(0, 0, new QTableWidgetItem("E-2101"));
    table->setItem(0, 1, new QTableWidgetItem("2026-11-21 16:41:08"));
    table->setItem(0, 2, new QTableWidgetItem("大厅入口"));
    table->setItem(0, 3, new QTableWidgetItem("人体侦测"));
    table->setItem(0, 4, new QTableWidgetItem("1 张"));
    auto* action_cell = new QWidget(table);
    auto* action_layout = new QHBoxLayout(action_cell);
    action_layout->setContentsMargins(4, 2, 4, 2);
    auto* find_detail = new QPushButton("查看详情", action_cell);
    action_layout->addWidget(find_detail , 0, Qt::AlignCenter);
    table->setCellWidget(0, 5, action_cell);

    panel_layout->addWidget(table, 1);

    connect(find_detail, &QPushButton::clicked, this, &LogReviewWindow::initDetail);
    return panel;
}

QWidget *LogReviewWindow::initEventFilterWidget()
{
    // 先画布局
    auto* filter_widget = new QWidget;
    auto* grid = new QGridLayout(filter_widget);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(4);
    // 画日期
    auto* date_edit = new QDateEdit(QDate::currentDate(), filter_widget);
    date_edit->setDisplayFormat("yyyy/MM/dd");
    date_edit->setCalendarPopup(true);
    // 画通道
    auto* channel_box = new QComboBox(filter_widget);
    channel_box->addItems({
        "全部通道",
        "CH01",
        "CH02",
        "CH03",
        "CH04"
    });
    // 开始时间和结束
    auto* start_time = new QTimeEdit(QTime(0, 0), filter_widget);
    auto* end_time = new QTimeEdit(QTime(23, 59), filter_widget);
    start_time->setDisplayFormat("HH:mm");
    end_time->setDisplayFormat("HH:mm");
    // 用 Grid 去画布局
    grid->addWidget(new QLabel("日期", filter_widget), 0, 0);
    grid->addWidget(date_edit, 1, 0);

    grid->addWidget(new QLabel("通道", filter_widget), 0, 1);
    grid->addWidget(channel_box, 1, 1);

    grid->addWidget(new QLabel("开始", filter_widget), 0, 2);
    grid->addWidget(start_time, 1, 2);

    grid->addWidget(new QLabel("结束", filter_widget), 0, 3);
    grid->addWidget(end_time, 1, 3);

    grid->setColumnStretch(4, 1);
    grid->addWidget(new QLabel("1 条记录", filter_widget), 1, 5);

    return filter_widget;
}

void LogReviewWindow::initDetail()
{
    auto* detail = new QWidget(this, Qt::Window);
    detail->setWindowTitle("事件详情");
    detail->resize(360, 180);
    detail->setAttribute(Qt::WA_DeleteOnClose);
    // 开始画
    auto* layout = new QVBoxLayout(detail);
    layout->addWidget(new QLabel("E-2101  人体侦测", detail));
    // 按钮
    auto* back = new QPushButton("返回", detail);
    layout->addWidget(back);
    // connect
    connect(back, &QPushButton::clicked, detail, &QWidget::close);
    detail->show();
}
