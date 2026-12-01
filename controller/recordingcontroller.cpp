#include "recordingcontroller.h"

RecordingController::RecordingController(QObject *parent)
    : QObject{parent}
{}

void RecordingController::watchCamera(CameraWorker *camera, int channel_number)
{
    auto start_segment = [this, camera, channel_number]{
        if(!camera->isOpen()){
            return;
        }
        const QString path = recording_model.createOutputPath(channel_number);
        if(path.isEmpty()){
            QMessageBox::warning(nullptr, "警告", "该路径无法成功配置");
            return;
        }
        qDebug() << "通道: " << channel_number << "准备录制: " << path;
        camera->startRecording(path);
    };
    // 监听 worker 中的摄像头开关信号
    connect(camera, &CameraWorker::opened, this, [start_segment](bool ok){
        if(ok){
            start_segment();
        }
    });
    connect(camera, &CameraWorker::segmentFinished, this, start_segment);
}