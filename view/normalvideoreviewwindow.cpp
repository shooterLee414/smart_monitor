#include "normalvideoreviewwindow.h"

NormalVideoReviewWindow::NormalVideoReviewWindow(QWidget *parent)
    : QWidget{parent}
{
    auto* page_layout = new QVBoxLayout(this);
    page_layout->setContentsMargins(12, 12, 12, 12);
    page_layout->setSpacing(10);
    page_layout->addWidget(top_and_under.initTopWidget("普通视频回看"));

    auto* tabs = initDoubleButton();
    page_layout->addWidget(tabs);
    auto* video_page = new QWidget(this);
    auto* image_page = new QWidget(this);

    auto* body_row = new QHBoxLayout(video_page);
    body_row->setContentsMargins(0, 0, 0, 0);
    body_row->addWidget(initSelectVideoListWidget());
    body_row->addWidget(initPlayerWidget(), 1);

    auto* body_image_row = new QHBoxLayout(image_page);
    body_image_row->setContentsMargins(0, 0, 0, 0);
    body_image_row->addWidget(initSelectImageListWidget());
    body_image_row->addWidget(initPreviewImageWidget(), 1);

    // 移动侦测
    body_stack = new QStackedLayout;
    body_stack->addWidget(video_page);  // 0: 视频筛选
    body_stack->addWidget(image_page);    // 1: 图片预览
    page_layout->addLayout(body_stack, 1);

    connect(tabs, &QTabBar::currentChanged, body_stack, &QStackedLayout::setCurrentIndex);
    body_stack->setCurrentIndex(tabs->currentIndex());

    page_layout->addWidget(top_and_under.initUnderWidget());
    initFloatingCaptureButton();
    connect(body_stack, &QStackedLayout::currentChanged, this, [this](int index){
        if(index == 0){
            capture_button->raise();
        }
    });
    image_detail = new ImageDetailWidget(this);
    body_stack->addWidget(image_detail);
    connect(this, &NormalVideoReviewWindow::thumbnailCliecked, this, [this](int picture_id, const QString& channel_name, const QString& capture_time, const QString& image_path, int video_type, const QVariant& video_position){
        image_detail->setImageInfo(picture_id, channel_name, capture_time, image_path, video_type, video_position);
        body_stack->setCurrentWidget(image_detail);
    });
    connect(image_detail, &ImageDetailWidget::pictureStepRequested, this, [this](int step){
        showPictureAt(current_picture_index + step);
    });
    connect(image_detail, &ImageDetailWidget::backRequested, this, [this, image_page]{
        body_stack->setCurrentWidget(image_page);
    });
    connect(image_detail, &ImageDetailWidget::findReleventVideo, this, [this](int current_picture_id){
        emit requestReleventVideo(current_picture_id);
    });
}

void NormalVideoReviewWindow::initFloatingCaptureButton()
{
    capture_button = new FloatingCaptureButton(this);
    capture_button->setFixedSize(44, 44);
    capture_button->setIcon(QIcon(":/image.png"));
    capture_button->setIconSize(QSize(20, 20));
    capture_button->setToolTip("截取当前画面");
    capture_button->setAccessibleName("截取当前画面");
    capture_button->setStyleSheet(
        "QPushButton { background-color: #223341; "
        "border: 1px solid #5684A3; border-radius: 22px; }");

    capture_button->move(320, 150);
    capture_button->raise();
}

QWidget *NormalVideoReviewWindow::initSelectVideoListWidget()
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
    video_channel_box = new QComboBox(select_video);
    video_channel_box->addItem("全部通道", 0);
    select_layout->addWidget(video_channel_box);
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
    // 添加查询按钮
    auto* search_button = new QPushButton("查询", select_video);
    select_layout->addWidget(search_button);
    connect(search_button, &QPushButton::clicked, select_video, [this, date_edit, start_time, end_time]{
        emit requestVideoList(date_edit->date(), video_channel_box->currentData().toInt(), start_time->time(), end_time->time());
    });
    // 展示记录的列表
    video_record_list = new QListWidget(select_video);
    video_record_list->setIconSize(QSize(36, 28));
    video_record_list->setStyleSheet("QListWidget { background: transparent; border: 0; color: #E6EDF3; }"
                               "QListWidget::item:selected { background: #223341; border-radius: 6px; }");
    video_count_label = new QLabel("0条", select_video);

    // 录像列表
    auto* list_header = new QHBoxLayout;
    list_header->addWidget(new QLabel("录像列表", select_video));
    list_header->addStretch();
    list_header->addWidget(video_count_label);
    select_layout->addLayout(list_header);
    select_layout->addWidget(video_record_list, 1);
    connect(video_record_list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item){
        const QString video_path = item->data(Qt::UserRole).toString();
        if(video_path.isEmpty()){
            player_widget->setSource(QUrl{});
            return;
        }
        player_widget->setSource(QUrl::fromLocalFile(QFileInfo(video_path).absoluteFilePath()));
    });

    return select_video;
}

QWidget *NormalVideoReviewWindow::initPreviewImageWidget()
{
    auto* image_panel = new QFrame(this);
    auto* panel_layout = new QVBoxLayout(image_panel);
    auto* grid_panel = new QWidget(image_panel);
    thumb_nail_grid = new QGridLayout(grid_panel);
    thumb_nail_grid->setContentsMargins(0, 0, 0, 0);
    thumb_nail_grid->setSpacing(10);
    panel_layout->addWidget(grid_panel, 1);
    // 建立页面的一些布局
    auto* page_layout = new QHBoxLayout;
    previous_picture_page_button = new QPushButton("上一页", image_panel);
    picture_page_label = new QLabel("0 / 0", image_panel);
    next_picture_page_button = new QPushButton("下一页", image_panel);
    page_layout->addWidget(previous_picture_page_button);
    page_layout->addWidget(picture_page_label, 1, Qt::AlignCenter);
    page_layout->addWidget(next_picture_page_button);
    panel_layout->addLayout(page_layout);
    connect(previous_picture_page_button, &QPushButton::clicked, this, [this]{
        --current_picture_page;
        renderPicturePage();
    });
    connect(next_picture_page_button, &QPushButton::clicked, this, [this]{
        ++current_picture_page;
        renderPicturePage();
    });
    renderPicturePage();
    return image_panel;
}

QTabBar* NormalVideoReviewWindow::initDoubleButton()
{
    tabs = new QTabBar(this);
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

QWidget *NormalVideoReviewWindow::initSelectImageListWidget()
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
    picture_channel_box = new QComboBox(select_video);
    picture_channel_box->addItem("全部通道", 0);
    select_layout->addWidget(picture_channel_box);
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
    // 添加查询按钮
    auto* search_button = new QPushButton("查询", select_video);
    select_layout->addWidget(search_button);
    connect(search_button, &QPushButton::clicked, select_video, [this, date_edit, start_time, end_time]{
        emit requestPictureList(date_edit->date(), picture_channel_box->currentData().toInt(), start_time->time(), end_time->time());
    });
    // 展示记录的列表
    picture_record_list = new QListWidget(select_video);
    picture_record_list->setIconSize(QSize(36, 28));
    picture_record_list->setStyleSheet("QListWidget { background: transparent; border: 0; color: #E6EDF3; }"
                               "QListWidget::item:selected { background: #223341; border-radius: 6px; }");
    // 录像列表
    picture_count_label = new QLabel("0 条", select_video);
    auto* list_header = new QHBoxLayout;
    list_header->addWidget(new QLabel("照片列表", select_video));
    list_header->addStretch();
    list_header->addWidget(picture_count_label);
    select_layout->addLayout(list_header);
    select_layout->addWidget(picture_record_list, 1);

    return select_video;
}

QWidget *NormalVideoReviewWindow::initPlayerWidget()
{
    player_widget = new VideoPlayerWidget(this);
    return player_widget;
}

QWidget *NormalVideoReviewWindow::createThumbnailCard(QWidget *parent, int picture_id, const QString &channel_name, const QString &capture_time, const QString& image_path)
{
    auto* card = new QFrame(parent);
    card->setObjectName("ThumbnailCard");
    // 进行布局
    auto* card_layout = new QVBoxLayout(card);
    card_layout->setContentsMargins(8, 8, 8, 8);
    card_layout->setSpacing(4);
    // 作出预览
    auto* preview = new QPushButton(card);
    preview->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    preview->setObjectName("thumbnailPreview");
    preview->setMinimumHeight(56);
    const QPixmap thumb_nail(image_path);
    if(thumb_nail.isNull()){
        preview->setIcon(QIcon(":/image.png"));
        preview->setIconSize(QSize(28, 28));
    }else{
        preview->setIcon(QIcon(thumb_nail));
        preview->setIconSize(QSize(240, 144));
    }
    connect(preview, &QPushButton::clicked, this, [this, picture_id]{
        for(int index = 0; index < picture_rows.size(); ++index){
            const QVariantMap row = picture_rows.at(index).toMap();
            if(row.value("picture_id").toInt() == picture_id){
                showPictureAt(index);
                return;
            }
        }
    });
    // 放入布局
    card_layout->addWidget(preview, 1);
    card_layout->addWidget(new QLabel(channel_name, card));
    auto* time = new QLabel(capture_time, card);
    time->setObjectName("thumbnailTime");
    card_layout->addWidget(time);

    return card;
}

void NormalVideoReviewWindow::playRelatedVideo(const QString &video_path, const QVariant &position)
{
    tabs->setCurrentIndex(0);
    body_stack->setCurrentIndex(0);
    player_widget->playFile(video_path, position);
}

void NormalVideoReviewWindow::showVideoList(const QVariantList &rows)
{
    // 先刷新一次
    video_record_list->clear();
    // 填入
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        const QString start = row.value("start_time").toDateTime().toString("HH:mm");
        const QString end = row.value("end_time").toDateTime().toString("HH:mm");
        const QString text = QString("%1 - %2\n通道 %3").arg(start, end).arg(row.value("channel_number").toInt());
        // 绘制
        auto* item = new QListWidgetItem(QIcon(":/video.png"), text, video_record_list);
        item->setSizeHint(QSize(0, 46));
        item->setData(Qt::UserRole, row.value("video_path"));
    }
    video_count_label->setText(QString("%1 条").arg(video_record_list->count()));
}

void NormalVideoReviewWindow::showChannels(const QVariantList &rows)
{
    for(QComboBox* box : {video_channel_box, picture_channel_box}){
        box->clear();
        box->addItem("全部通道", 0);
        for(const QVariant& value : rows){
            const QVariantMap row = value.toMap();
            box->addItem(row.value("channel_name").toString(), row.value("channel_id").toInt());
        }
    }
}

void NormalVideoReviewWindow::showPictures(const QVariantList &rows)
{
    picture_rows = rows;
    picture_record_list->clear();
    for(const QVariant& value : rows){
        const QVariantMap row = value.toMap();
        const QString channel_name = row.value("channel_name").toString();
        const QString capture_time = row.value("capture_time").toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        auto* item = new QListWidgetItem(QIcon(":/image.png"), QString("%1\n%2").arg(channel_name, capture_time), picture_record_list);
        item->setSizeHint(QSize(0, 46));
    }
    picture_count_label->setText(QString("%1 条").arg(rows.size()));
    current_picture_page = 0;
    renderPicturePage();
}

void NormalVideoReviewWindow::renderPicturePage()
{
    // 刷新时先删除旧卡片
    while(QLayoutItem* item = thumb_nail_grid->takeAt(0)){
        delete item->widget();
        delete item;
    }
    // 刻画页面
    const int first = current_picture_page * pictures_per_page;
    const int end = qMin(first + pictures_per_page, picture_rows.size());
    // 更新新卡片
    QWidget* image_panel = thumb_nail_grid->parentWidget();
    for(int i = first; i < end; ++i){
        const QVariantMap row = picture_rows.at(i).toMap();
        const int picture_id = row.value("picture_id").toInt();
        const QString channel_name = row.value("channel_name").toString();
        const QString capture_time = row.value("capture_time").toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        const QString image_path = row.value("image_path").toString();
        // 卡片
        auto* card = createThumbnailCard(image_panel, picture_id, channel_name, capture_time, image_path);
        const int cell = i - first;
        thumb_nail_grid->addWidget(card, int(cell/3), int(cell%3));
    }
    const int page_count = (picture_rows.size() + pictures_per_page - 1) / pictures_per_page;
    previous_picture_page_button->setEnabled(current_picture_page > 0);
    next_picture_page_button->setEnabled(current_picture_page + 1 < page_count);
    picture_page_label->setText(page_count == 0 ? QStringLiteral("0 / 0") : QStringLiteral("%1 / %2").arg(current_picture_page + 1).arg(page_count));
}

void NormalVideoReviewWindow::showPictureAt(int index)
{
    if(index < 0 || index >= picture_rows.size()){
        return;
    }
    current_picture_index = index;
    const QVariantMap row = picture_rows.at(index).toMap();
    image_detail->setPictureNavigationEnabled(index > 0, index + 1 < picture_rows.size());
    emit thumbnailCliecked(row.value("picture_id").toInt(),
                           row.value("channel_name").toString(),
                           row.value("capture_time").toDateTime().toString("yyyy-MM-dd HH:mm:ss"),
                           row.value("image_path").toString(),
                           row.value("video_type").toInt(),
                           row.value("video_position_ms"));
    const int page = index / pictures_per_page;
    if(page != current_picture_page){
        current_picture_page = page;
        renderPicturePage();
    }
}
