#include "cameracontroller.h"
#include <QDebug>
#include <utility>

CameraController::CameraController(QObject *parent)
    : QObject{parent}
{
    detection_pool.setMaxThreadCount(1);
    detection_timer.setInterval(100);
    connect(&detection_timer, &QTimer::timeout, this, &CameraController::detectNextFrame);
}

CameraController::~CameraController()
{
    detection_timer.stop();
    detection_pool.waitForDone();
}

void CameraController::setDetectionEnabled(bool enabled)
{
    if (detection_enabled == enabled) {
        return;
    }

    detection_enabled = enabled;
    resetDetectionFrames();
    if (enabled) {
        detection_timer.start();
    } else {
        detection_timer.stop();
    }
}

void CameraController::resetDetectionFrames()
{
    ++detection_generation;
    channels = {};
    next_channel_index = 0;
}

void CameraController::processFrame(int channel_index, const cv::Mat &frame)
{
    if (channel_index < 0 || channel_index >= static_cast<int>(channels.size()) || frame.empty()) {
        return;
    }

    auto& channel = channels[channel_index];
    if (detection_enabled) {
        channel.pending_frame = frame;
    }

    cv::Mat display = frame;
    if (!channel.boxes.empty() && channel.detection_size == frame.size()) {
        display = YoloDemo::drawDetection(frame, channel.boxes);
    }

    const QImage image(display.data, display.cols, display.rows, display.step[0], QImage::Format_BGR888);
    emit previewFrameReady(channel_index, image.copy());
}

void CameraController::detectNextFrame()
{
    if (inference_running) {
        return;
    }

    const int channel_count = static_cast<int>(channels.size());
    for (int offset = 0; offset < channel_count; ++offset) {
        const int channel_index = (next_channel_index + offset) % channel_count;
        auto& pending = channels[channel_index].pending_frame;
        if (pending.empty()) {
            continue;
        }

        inference_running = true;
        next_channel_index = (channel_index + 1) % channel_count;
        const auto generation = detection_generation;
        detection_pool.start([this, channel_index, generation, frame = std::exchange(pending, cv::Mat{})] {
            std::vector<cv::Rect> boxes;
            bool success = false;
            if (!model_ready) {
                model_ready = yolo.loadModel("models/yolo26n.onnx");
            }
            if (model_ready) {
                try {
                    boxes = yolo.detectPersonBoxes(frame);
                    success = true;
                } catch (const cv::Exception& error) {
                    qWarning() << "人体检测失败：" << error.what();
                }
            }

            QMetaObject::invokeMethod(this, [this, channel_index, generation, frame_size = frame.size(),
                                            success, boxes = std::move(boxes)]() mutable {
                inference_running = false;
                if (generation != detection_generation) {
                    return;
                }
                if (!success) {
                    setDetectionEnabled(false);
                    emit detectionUnavailable();
                    return;
                }

                auto& channel = channels[channel_index];
                channel.detection_size = frame_size;
                channel.boxes = std::move(boxes);
            }, Qt::QueuedConnection);
        });
        return;
    }
}
