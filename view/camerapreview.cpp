#include "camerapreview.h"
#include "model/cameraworker.h"
#include <QPixmap>
#include <QResizeEvent>
#include <QSize>

CameraPreview::CameraPreview(QWidget *parent)
    : QWidget{parent}
{
    preview_label = new QLabel("等待摄像头接入...", this);
    preview_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    preview_label->setObjectName("cameraPreviewScreen");
    preview_label->setAlignment(Qt::AlignCenter);
    updatePreview();
}

void CameraPreview::startCamera(const QCameraDevice& device)
{
    stopLocalVideo();
    // 创建并绑定信号
    if (!worker) {
        worker = new CameraWorker(this);
        // 采集到的显示帧
        connect(worker, &CameraWorker::frameReady, this, &CameraPreview::showFrame);
        // 采集到的原始 cv::Mat 帧
        connect(worker, &CameraWorker::rawFrameReady, this, &CameraPreview::rawFrameCapture);
        // 错误或状态信息直接展示在屏幕上
        connect(worker, &CameraWorker::errorOccurred, this, &CameraPreview::showStatus);
        emit cameraWorkerCreated(worker);
    }

    worker->openCamera(device);
}

void CameraPreview::showFrame(const QImage &image)
{
    if (image.isNull()) {
        return;
    }
    latest_frame = image.copy();
    latest_frame.setDevicePixelRatio(1.0);
    updatePreview();
}

void CameraPreview::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    updatePreview();
}

void CameraPreview::updatePreview()
{
    const QRect area = contentsRect();
    const QSize aspect_ratio(16, 9);
    const QSize fitted_size = aspect_ratio.scaled(area.size(), Qt::KeepAspectRatio);
    QRect preview_rect(QPoint{}, fitted_size);
    preview_rect.moveCenter(area.center());
    preview_label->setGeometry(preview_rect);

    const QSize image_area = preview_label->contentsRect().size();
    if (!latest_frame.isNull() && !image_area.isEmpty()) {
        const QImage expanded = latest_frame.scaled(image_area, Qt::KeepAspectRatioByExpanding);

        const int left = (expanded.width() - image_area.width()) / 2;
        const int top = (expanded.height() - image_area.height()) / 2;
        const QImage cropped = expanded.copy(left, top, image_area.width(), image_area.height());

        preview_label->setPixmap(QPixmap::fromImage(cropped));
    }
}

void CameraPreview::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton){
        emit doubleClicked();
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void CameraPreview::showStatus(const QString& message)
{
    latest_frame = QImage();
    preview_label->setText(message);
}

void CameraPreview::stopCamera()
{
    delete worker;
    worker = nullptr;
    showStatus(QStringLiteral("等待摄像头接入…"));
}

void CameraPreview::setSelected(bool selected)
{
    if(selected){
        preview_label->setStyleSheet(QStringLiteral("border: 1px solid #73BCEB;"));
    }else{
        preview_label->setStyleSheet(QString());
    }
}

void CameraPreview::playLocalVideo(const QUrl &source)
{
    if(!local_player){
        local_player = new QMediaPlayer(this);
        auto* sink = new QVideoSink(local_player);
        local_player->setVideoSink(sink);
        connect(sink, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame& frame){
            const QImage image = frame.toImage();
            if (!image.isNull()) {
                showFrame(image);
                emit localVideoFrameReady(image);
            }
        });
    }
    local_player->setSource(source);
    local_player->setLoops(QMediaPlayer::Infinite);
    local_player->play();
}

void CameraPreview::stopLocalVideo()
{
    if(local_player){
        local_player->stop();
    }
}

QImage CameraPreview::latestFrame() const
{
    return latest_frame;
}
