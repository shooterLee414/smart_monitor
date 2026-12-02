#include "cameracontroller.h"
#include "model/cameradevicemodel.h"
#include "yolo_demo_test/yolodemo.h"

CameraController::CameraController(QObject *parent)
    : QObject{parent}
{
    auto* device_model = new CameraDeviceModel(this);
    connect(device_model, &CameraDeviceModel::cameraInputsChanged, this, &CameraController::cameraInputsChanged);
}

QList<QCameraDevice> CameraController::listCamera() const
{
    return CameraDeviceModel::listCameras();
}

void CameraController::setDetectionInterval(int milliseconds)
{
    detection_interval_ms = milliseconds;
}

void CameraController::setDetectionWorker(DetectionWorker *worker)
{
    detection_worker = worker;
}

void CameraController::requestDetection(const cv::Mat &frame, int channel_number)
{
    auto* worker = detection_worker;
    const quint64 generation = detection_generation;
    // 去程：主线程丢到后台线程
    // 往后台线程传入一帧深拷贝的照片，然后马上返回，用 QueuedConnection 的形式
    detection_pending = QMetaObject::invokeMethod(worker, [this, worker, frame_copy = frame.clone(), generation, channel_number] {
        // 进入后台线程
        const auto boxes = worker->detectPersonBoxes(frame_copy);
        // 回程：后台线程回到主线程，把结果带回去
        QMetaObject::invokeMethod(this, [this, boxes, generation, channel_number] {
            // 告知后台空出
            detection_pending = false;
            if (detection_enabled && generation == detection_generation) {
                last_boxes = boxes;
                if (channel_number <= 0) {
                    return;
                }

                if (!boxes.empty()) {
                    empty_detection_count = 0;
                    if (!person_present) {
                        person_present = true;
                        emit personEntered(channel_number);
                        remaining_event_shots = 3;
                        event_shot_channel = channel_number;
                        event_shot_timer.invalidate();
                    }
                } else if (person_present) {
                    ++empty_detection_count;
                    if (empty_detection_count >= 3) {
                        person_present = false;
                        empty_detection_count = 0;
                    }
                }
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraController::setDetectionEnabled(bool enabled)
{
    qDebug() << "人体检测开: " << enabled;
    detection_enabled = enabled && (detection_worker != nullptr);
    if(!detection_enabled){
        resetDetectionState();
    }
}

void CameraController::processFrame(const cv::Mat &frame, int channel_number)
{
    cv::Mat display = frame;
    // 若开启检测，通过 YOLO 获取检测框并绘制在画面上
    if (detection_enabled) {
        // 给他加上计时器
        // 从 100 加到 200 性能明显优化
        if (!detection_pending && (!detection_timer.isValid() || detection_timer.elapsed() >= detection_interval_ms)) {
            detection_timer.start();
            requestDetection(frame, channel_number);
        }
        display = YoloDemo::drawDetection(frame, last_boxes);
    }

    // 将 OpenCV 的 BGR 矩阵封装为 Qt 的 QImage
    QImage image(display.data, display.cols, display.rows, display.step[0], QImage::Format_BGR888);

    // 深拷贝发出
    const QImage preview_image = image.copy();
    emit previewFrameReady(preview_image);
    if(detection_enabled && remaining_event_shots > 0 && channel_number == event_shot_channel && (!event_shot_timer.isValid() || event_shot_timer.elapsed() >= 300)){
        const int shot_index = 4 - remaining_event_shots;
        --remaining_event_shots;
        event_shot_timer.start();
        emit eventSnapshotReady(channel_number, preview_image, shot_index);
    }
}

void CameraController::resetDetectionState()
{
    ++detection_generation;
    detection_timer.invalidate();
    last_boxes.clear();
    person_present = false;
    empty_detection_count = 0;
    remaining_event_shots = 0;
    event_shot_timer.invalidate();
    event_shot_channel = 0;
}

