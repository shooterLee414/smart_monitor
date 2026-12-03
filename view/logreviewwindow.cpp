#include "logreviewwindow.h"
#include <QStackedLayout>

LogReviewWindow::LogReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* log_page = new QVBoxLayout(this);
    log_page->setContentsMargins(12, 12, 12, 12);
    log_page->setSpacing(8);
    log_page->addWidget(top_and_under.initTopWidget("日志查看"));
    log_tabs = initDoubleButton();
    log_tabs->setCurrentIndex(1);
    log_page->addWidget(log_tabs, 0, Qt::AlignHCenter);
    // 日志
    operation_table = new QTableWidget(0, 4, this);
    operation_table->setHorizontalHeaderLabels({"编号", "操作者", "时间", "动作"});
    operation_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    operation_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 接入切换
    auto* body_stack = new QStackedLayout;
    body_stack->addWidget(operation_table);      // 0 对应操作日志
    body_stack->addWidget(initEventLogWidget()); // 1 对应异常日志
    log_page->addLayout(body_stack, 1);
    body_stack->setCurrentIndex(log_tabs->currentIndex());
    // connect
    connect(log_tabs, &QTabBar::currentChanged, body_stack, &QStackedLayout::setCurrentIndex);
    connect(log_tabs, &QTabBar::currentChanged, this, &LogReviewWindow::requestCurrentLogs);
    log_page->addWidget(top_and_under.initUnderWidget());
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
    table = new QTableWidget(0, 6, panel);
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
    panel_layout->addWidget(table, 1);

    auto* page_layout = new QHBoxLayout;
    previous_event_page_button = new QPushButton("上一页", panel);
    event_page_label = new QLabel("0 / 0", panel);
    next_event_page_button = new QPushButton("下一页", panel);
    page_layout->addWidget(previous_event_page_button);
    page_layout->addWidget(event_page_label, 1, Qt::AlignCenter);
    page_layout->addWidget(next_event_page_button);
    panel_layout->addLayout(page_layout);
    connect(previous_event_page_button, &QPushButton::clicked, this, [this] {
        requestEventLogPage(current_event_page - 1);
    });
    connect(next_event_page_button, &QPushButton::clicked, this, [this] {
        requestEventLogPage(current_event_page + 1);
    });

    const auto disable_paging = [this] {
        previous_event_page_button->setEnabled(false);
        next_event_page_button->setEnabled(false);
    };
    disable_paging();
    connect(date_edit, &QDateEdit::dateChanged, this, disable_paging);
    connect(channel_box, &QComboBox::currentIndexChanged, this, disable_paging);
    connect(start_time, &QTimeEdit::timeChanged, this, disable_paging);
    connect(end_time, &QTimeEdit::timeChanged, this, disable_paging);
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
    date_edit = new QDateEdit(QDate::currentDate(), filter_widget);
    date_edit->setDisplayFormat("yyyy/MM/dd");
    date_edit->setCalendarPopup(true);
    // 画通道
    channel_box = new QComboBox(filter_widget);
    channel_box->addItem("全部通道", 0);
    channel_box->addItem("CH_01", 1);
    channel_box->addItem("CH_02", 2);
    channel_box->addItem("CH_03", 3);
    channel_box->addItem("CH_04", 4);
    // 开始时间和结束
    start_time = new QTimeEdit(QTime(0, 0), filter_widget);
    end_time = new QTimeEdit(QTime(23, 59), filter_widget);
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
    auto* search_button = new QPushButton("查询", filter_widget);
    grid->addWidget(search_button, 1, 4, Qt::AlignLeft);
    connect(search_button, &QPushButton::clicked, this, &LogReviewWindow::requestCurrentLogs);

    record_count = new QLabel("0 条记录", filter_widget);
    grid->addWidget(record_count, 1, 5);

    return filter_widget;
}

void LogReviewWindow::initDetail(const QVariantMap& row)
{
    auto* detail = new QWidget(this, Qt::Window);
    detail->setWindowTitle("事件详情");
    detail->resize(360, 180);
    detail->setAttribute(Qt::WA_DeleteOnClose);
    // 开始画
    auto* layout = new QVBoxLayout(detail);
    const QString event_text = QString("事件 %1  %2")
        .arg(row.value("log_id").toString(), row.value("log_text").toString());
    auto* event_label = new QLabel(event_text, detail);
    event_label->setTextFormat(Qt::PlainText);
    event_label->setWordWrap(true);
    layout->addWidget(event_label);
    // 播放录像
    // 日志详情
    const QString video_path = row.value("video_path").toString();
    auto* play_button = new QPushButton("播放录像", detail);
    play_button->setEnabled(!video_path.isEmpty());
    layout->addWidget(play_button);

    connect(play_button, &QPushButton::clicked, this, [this, detail, video_path] {
        if (!QFileInfo(video_path).isFile()) {
            QMessageBox::information(detail, "播放录像", "找不到关联的录像文件");
            return;
        }
        emit requestPlayEventVideo(video_path);
        detail->close();
    });
    const int event_id = row.value("log_id").toInt();
    auto* pictures_button = new QPushButton("查看关联照片", detail);
    pictures_button->setEnabled(event_id > 0 && row.value("picture_count").toInt() > 0);
    layout->addWidget(pictures_button);
    connect(pictures_button, &QPushButton::clicked, detail, [this, detail, event_id] {
        emit requestViewEventPictures(event_id);
        detail->close();
    });
    // 按钮
    auto* back = new QPushButton("返回", detail);
    layout->addWidget(back);
    // connect
    connect(back, &QPushButton::clicked, detail, &QWidget::close);
    detail->show();
}

void LogReviewWindow::requestCurrentLogs()
{
    if (log_tabs->currentIndex() == 0) {
        emit requestOperationLogs();
        return;
    }
    requestEventLogPage(1);
}

void LogReviewWindow::requestEventLogPage(int page)
{
    const QTime start = start_time->time();
    const QTime end = end_time->time();
    if(start > end){
        QMessageBox::information(this, "提示", "开始时间不能晚于结束时间");
        return;
    }
    emit requestLogs(date_edit->date(), channel_box->currentData().toInt(), start, end, page);
}

void LogReviewWindow::receiveDetailLogs(QVariantList logs, int page, int page_count, int total_count)
{
    current_event_page = page;
    event_page_label->setText(QString("%1 / %2").arg(page_count > 0 ? page : 0).arg(page_count));
    previous_event_page_button->setEnabled(page > 1);
    next_event_page_button->setEnabled(page < page_count);
    table->setRowCount(logs.size());
    record_count->setText(QString("%1 条记录").arg(total_count));
    for(int i = 0; i < logs.size(); ++i){
        const QVariantMap row = logs.at(i).toMap();
        table->setItem(i, 0, new QTableWidgetItem(row.value("log_id").toString()));
        table->setItem(i, 1, new QTableWidgetItem(row.value("log_time").toString()));
        table->setItem(i, 2, new QTableWidgetItem(row.value("channel_number").toString()));
        table->setItem(i, 3, new QTableWidgetItem(row.value("log_text").toString()));
        table->setItem(i, 4, new QTableWidgetItem(QStringLiteral("%1 张").arg(row.value("picture_count").toInt())));
        auto* action_cell = new QWidget(table);
        auto* action_layout = new QHBoxLayout(action_cell);
        action_layout->setContentsMargins(4, 2, 4, 2);
        auto* find_detail = new QPushButton("查看详情", action_cell);
        action_layout->addWidget(find_detail, 0, Qt::AlignCenter);
        connect(find_detail, &QPushButton::clicked, this, [this, row] {
            initDetail(row);
        });
        table->setCellWidget(i, 5, action_cell);
    }
}

void LogReviewWindow::receiveOperationLogs(QVariantList logs)
{
    operation_table->setRowCount(logs.size());
    for (int i = 0; i < logs.size(); ++i) {
        const QVariantMap row = logs.at(i).toMap();
        operation_table->setItem(i, 0, new QTableWidgetItem(row.value("log_id").toString()));
        operation_table->setItem(i, 1, new QTableWidgetItem(row.value("user_name").toString()));
        operation_table->setItem(i, 2, new QTableWidgetItem(row.value("log_time").toString()));
        operation_table->setItem(i, 3, new QTableWidgetItem(row.value("log_text").toString()));
    }
}
