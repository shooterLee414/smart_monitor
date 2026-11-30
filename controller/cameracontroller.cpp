#include "cameracontroller.h"
#include "model/cameradevicemodel.h"

CameraController::CameraController(QObject *parent)
    : QObject{parent}
{

}

QList<QCameraDevice> CameraController::listCamera() const
{
    return CameraDeviceModel::listCameras();
}

void CameraController::setDetectionEnabled(bool enabled)
{
    qDebug() << "人体检测开: " << enabled;
    // 检测
    if (enabled && !model_ready) {
        model_ready = yolo.loadModel("models/yolo26n.onnx");
    }
    detection_enabled = enabled && model_ready;
}

void CameraController::processFrame(const cv::Mat &frame)
{
    cv::Mat display = frame;

    // 若开启检测，通过 YOLO 获取检测框并绘制在画面上
    if (detection_enabled) {
        auto boxes = yolo.detectPersonBoxes(frame);
        display = yolo.drawDetection(frame, boxes);
    }

    // 将 OpenCV 的 BGR 矩阵封装为 Qt 的 QImage
    QImage image(display.data, display.cols, display.rows, display.step[0], QImage::Format_BGR888);

    // 深拷贝发出
    emit previewFrameReady(image.copy());
}
