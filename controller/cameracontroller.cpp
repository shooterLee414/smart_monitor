#include "cameracontroller.h"

CameraController::CameraController(QWidget *parent)
    : QWidget{parent}
{}

void CameraController::setDetectionEnabled(bool enabled)
{
    qDebug() << "人体检测开: " << enabled;
    if(enabled && !model_ready){
        model_ready = yolo.loadModel("models/yolo26n.onnx");
    }
    detection_enabled = enabled && model_ready;
}

void CameraController::processFrame(const cv::Mat &frame)
{
    cv::Mat display = frame;
    if(detection_enabled){
        auto boxes = yolo.detectPersonBoxes(frame);
        display = yolo.drawDetection(frame, boxes);
    }
    QImage image(display.data, display.cols, display.rows, display.step[0], QImage::Format_BGR888);
    emit previewFrameReady(image.copy());
}
