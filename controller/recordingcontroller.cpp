#include "recordingcontroller.h"

RecordingController::RecordingController(QObject *parent)
    : QObject{parent}
{}

void RecordingController::watchCamera(CameraWorker *camera, int channel_number)
{
    if (!camera || channel_number < 1 || channel_number > 4) {
        return;
    }
    cameras[channel_number - 1] = camera;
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
    // 连接
    connect(camera, &CameraWorker::recordingSaved, this, [this, channel_number](const QString& path, const QDateTime& started_at, const QDateTime& ended_at, qint64 size, int video_type){
        if(recording_model.insertCompletedVideo(channel_number, path, started_at, ended_at, size, video_type)){
            qDebug() << "录像已入库，通道：" << channel_number << "类型：" << video_type << path;
        }else{
            qDebug() << "录像入库失败，通道：" << channel_number << path;
        }
    });
}

void RecordingController::requestEventRecording(int channel_number)
{
    if (channel_number < 1 || channel_number > 4) {
        return;
    }

    const auto& camera = cameras[channel_number - 1];
    if (!camera || !camera->isOpen()) {
        return;
    }

    qDebug() << "收到事件录像请求，通道：" << channel_number;
    const QString path = recording_model.createOutputPath(channel_number);
    if (path.isEmpty()) {
        qWarning() << "无法生成事件录像路径，通道：" << channel_number;
        return;
    }
    camera->requestEventRecording(path);
}
