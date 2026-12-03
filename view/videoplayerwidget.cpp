#include "videoplayerwidget.h"
#include <QMessageBox>
#include <QVideoFrame>
#include <QVideoSink>


VideoPlayerWidget::VideoPlayerWidget(QWidget* parent) : QFrame(parent) {
    setObjectName("ReviewPlayer");
    auto* player_layout = new QVBoxLayout(this);
    player_layout->setContentsMargins(12, 12, 12, 12);
    player_layout->setSpacing(8);
    // 创建上方的播放画面
    player = new QMediaPlayer(this);
    // connect(player, &QMediaPlayer::seekableChanged, this, &VideoPlayerWidget::playWhenSeekable);
    // 更改信号连接，调用同一个函数，用队列去处理
    connect(player, &QMediaPlayer::seekableChanged, this, &VideoPlayerWidget::playWhenSeekable, Qt::QueuedConnection);
    connect(player, &QMediaPlayer::mediaStatusChanged, this, &VideoPlayerWidget::playWhenSeekable, Qt::QueuedConnection);
    auto* video_widget = new QVideoWidget(this);
    video_sink = video_widget->videoSink();
    video_widget->setObjectName("ReviewScreen");
    player_layout->addWidget(video_widget, 1);
    player->setVideoOutput(video_widget);
    // 创建一个标签，默认为隐藏态，只有找不到视频的时候才会出现
    play_back_status = new QLabel(this);
    player_layout->addWidget(play_back_status);
    play_back_status->hide();
    // 这一段 connect 主要用于判断视频文件到底是不是真的打得开
    connect(player, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString& error_text){
        // 打不开的话就要进行清空和返回
        pending_position_ms = -1;
        play_back_status->setText("录像无法播放");
        play_back_status->show();
        qDebug() << "录像播放失败" << error_text;
    });
    // 创建时间和进度条
    auto* progress_layout = new QHBoxLayout;
    auto* progress_slider = new QSlider(Qt::Horizontal, this);
    progress_slider->setRange(0, 0);
    auto* current_time_label = new QLabel("00:00", this);
    auto* total_time_label = new QLabel("00:00", this);
    progress_layout->addWidget(current_time_label);
    progress_layout->addWidget(progress_slider, 1);
    progress_layout->addWidget(total_time_label);
    player_layout->addLayout(progress_layout);
    auto format_time = [](qint64 milli_second){
        const qint64 seconds = milli_second/1000;
        return QString("%1:%2").arg(seconds / 60, 2, 10, QChar('0')).arg(seconds % 60, 2, 10, QChar('0'));
    };
    connect(player, &QMediaPlayer::durationChanged, this, [progress_slider ,total_time_label, format_time](qint64 duration){
        progress_slider->setMaximum(static_cast<int>(duration));
        total_time_label->setText(format_time(duration));
    });
    connect(player, &QMediaPlayer::positionChanged, this, [progress_slider, current_time_label, format_time](qint64 position){
        if(!progress_slider->isSliderDown()){
            progress_slider->setValue(static_cast<int>(position));
        }
        current_time_label->setText(format_time(position));
    });
    connect(progress_slider, &QSlider::sliderReleased, this, [this, progress_slider]{
        if(player->isSeekable()){
            player->setPosition(progress_slider->sliderPosition());
        }
    });
    // 播放停止和倍速
    auto* control_layout = new QHBoxLayout;
    auto* play_button = new QPushButton("播放", this);
    auto* pause_button = new QPushButton("暂停", this);
    auto* stop_button = new QPushButton("停止", this);
    control_layout->addWidget(play_button);
    control_layout->addWidget(pause_button);
    control_layout->addWidget(stop_button);
    connect(play_button, &QPushButton::clicked, this, [this]{
        playWhenSeekable();
        if(pending_position_ms < 0){
            player->play();
        }
    });
    connect(pause_button, &QPushButton::clicked, player, &QMediaPlayer::pause);
    connect(stop_button, &QPushButton::clicked, this, &VideoPlayerWidget::stopPlayBack);
    auto* speed_box = new QComboBox(this);
    speed_box->addItem("1×", 1.0);
    speed_box->addItem("2×", 2.0);
    speed_box->addItem("3×", 3.0);
    speed_box->addItem("4×", 4.0);
    connect(speed_box, &QComboBox::currentIndexChanged, this, [this, speed_box](int index){
        if(index >= 0){
            const qreal rate = speed_box->itemData(index).toDouble();
            player->setPlaybackRate(rate);
        }
    });
    control_layout->addWidget(speed_box);
    control_layout->addStretch();
    player_layout->addLayout(control_layout);
}


// 实现跳转
void VideoPlayerWidget::playWhenSeekable()
{
    const auto status = player->mediaStatus();
    const bool media_ready = status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia || status == QMediaPlayer::EndOfMedia;
    if (!player->isSeekable() || pending_position_ms < 0 || !media_ready) {
        return;
    }
    const qint64 target = pending_position_ms;
    pending_position_ms = -1;
    player->setPosition(target);
}

void VideoPlayerWidget::playFile(const QString &video_path, const QVariant &position)
{
    bool ok = false;
    const qint64 position_ms = position.toLongLong(&ok);
    const QFileInfo file(video_path);
    if(!ok || position_ms < 0 || !file.isFile()){
        qDebug() << "录像路径或抓拍位置无效" << video_path << position;
        return;
    }
    pending_position_ms = position_ms;
    recording_path = video_path;
    // 检查录像文件是否存在
    const QUrl source = QUrl::fromLocalFile(file.absoluteFilePath());
    if(player->source() == source){
        playWhenSeekable();
    }else{
        play_back_status->hide();
        video_sink->setVideoFrame(QVideoFrame{});
        // 如果换了新录像，就重新开始设置并加载
        player->setSource(source);
    }
}

void VideoPlayerWidget::setSource(const QString &video_path)
{
    // 通过路径去本地磁盘查找到底存不存在
    const QFileInfo file(video_path);
    if(!file.isFile() || video_path.isEmpty()){
        // 先暂停
        stopPlayBack();
        recording_path.clear();
        // 将路径设为空并且展示 Label 错误
        player->setSource(QUrl{});
        play_back_status->setText(video_path.isEmpty() ? "录像路径为空" : "录像路径或文件不存在");
        play_back_status->show();
        return;
    }
    recording_path = video_path;
    const QUrl source = QUrl::fromLocalFile(file.absoluteFilePath());
    // 如果通过就先隐藏
    if(player->source() == source){
        return;
    }
    play_back_status->hide();
    pending_position_ms = -1;
    video_sink->setVideoFrame(QVideoFrame{});
    player->setSource(source);
}

void VideoPlayerWidget::captureSnapshot()
{
    const QVideoFrame frame = video_sink->videoFrame();
    if (recording_path.isEmpty() || !frame.isValid() || pending_position_ms >= 0
        || player->playbackState() == QMediaPlayer::StoppedState || player->error() != QMediaPlayer::NoError) {
        QMessageBox::information(this, "回放抓拍", "请先播放录像，等待画面显示后再抓拍。");
        return;
    }
    const QImage image = frame.toImage();
    if (image.isNull()) {
        QMessageBox::warning(this, "回放抓拍", "无法截取当前画面。");
        return;
    }
    const qint64 position_ms = frame.startTime() < 0 ? player->position() : frame.startTime() / 1000;
    emit snapshotReady(image, recording_path, position_ms);
}

void VideoPlayerWidget::stopPlayBack()
{
    pending_position_ms = -1;
    player->stop();
    video_sink->setVideoFrame(QVideoFrame{});
}

void VideoPlayerWidget::hideEvent(QHideEvent *event)
{
    stopPlayBack();
    QFrame::hideEvent(event);
}
