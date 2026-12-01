#include "cameracontroller.h"
#include "model/cameradevicemodel.h"

YoloDemo CameraController::yolo;
bool CameraController::model_ready = false;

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

bool CameraController::preloadDetectionModel()
{
    if (!model_ready) {
        model_ready = yolo.loadModel("models/yolo26n.onnx");
    }
    return model_ready;
}

void CameraController::setDetectionInterval(int milliseconds)
{
    detection_interval_ms = milliseconds;
}

void CameraController::setDetectionEnabled(bool enabled)
{
    qDebug() << "人体检测开: " << enabled;
    detection_enabled = enabled && model_ready;
    if(!detection_enabled){
        detection_timer.invalidate();
        last_boxes.clear();
    }
}

void CameraController::processFrame(const cv::Mat &frame)
{
    cv::Mat display = frame;
    // 若开启检测，通过 YOLO 获取检测框并绘制在画面上
    if (detection_enabled) {
        // 给他加上计时器
        // 从 100 加到 200 性能明显优化
        if(!detection_timer.isValid() || detection_timer.elapsed() >= detection_interval_ms){
            detection_timer.start();
            last_boxes = yolo.detectPersonBoxes(frame);
        }
        display = yolo.drawDetection(frame, last_boxes);
    }

    // 将 OpenCV 的 BGR 矩阵封装为 Qt 的 QImage
    QImage image(display.data, display.cols, display.rows, display.step[0], QImage::Format_BGR888);

    // 深拷贝发出
    emit previewFrameReady(image.copy());
}

