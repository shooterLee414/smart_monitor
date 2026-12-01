#include "recordingcontroller.h"

RecordingController::RecordingController(QObject *parent)
    : QObject{parent}
{}

void RecordingController::watchCamera(CameraWorker *camera, int channel_number)
{
    // 监听 worker 中的摄像头开关信号
    connect(camera, &CameraWorker::opened, this, [this, camera, channel_number](bool ok){
        if(!ok){
            return;
        }
        const QString path = recording_model.createOutputPath(channel_number);
        if(path.isEmpty()){
            QMessageBox::warning(nullptr, "警告", "该路径无法成功配置");
            return;
        }
        qDebug() << "通道: " << channel_number << "准备录制: " << path;
        camera->startRecording(path);
    });

}