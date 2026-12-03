#include "recordingcontroller.h"

RecordingController::RecordingController(QObject *parent)
    : QObject{parent}
{}

QString RecordingController::setVideoSaveDirectory(const QString &directory)
{
    return recording_model.setVideoSaveDirectory(directory);
}

void RecordingController::watchCamera(CameraWorker *camera, int channel_number)
{
    if (!camera || channel_number < 1 || channel_number > 4) {
        return;
    }
    cameras[channel_number - 1] = camera;
    event_triggered_at[channel_number - 1] = QDateTime();
    event_ids[channel_number - 1] = 0;
    event_shot_count[channel_number - 1] = 0;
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
        int event_id = 0;
        if(video_type == 1){
            event_id = event_ids[channel_number - 1];
            event_triggered_at[channel_number - 1] = QDateTime();
            event_ids[channel_number - 1] = 0;
            event_shot_count[channel_number - 1] = 0;
        }

        const int video_id = recording_model.insertCompletedVideo(
            channel_number, path, started_at, ended_at, size, video_type);
        if(video_id <= 0){
            qWarning() << "录像入库失败，通道：" << channel_number << path;
            return;
        }
        qDebug() << "录像已入库，通道：" << channel_number << "类型：" << video_type << path;

        if(video_type == 1){
            if(event_id <= 0 || !recording_model.attachVideoToEvent(event_id, video_id)){
                qWarning() << "事件录像关联失败，通道：" << channel_number
                           << "事件：" << event_id << "录像：" << video_id;
                return;
            }
            qDebug() << "事件录像已关联，事件：" << event_id << "录像：" << video_id;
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
    const QDateTime triggered_at = QDateTime::currentDateTime();
    if (!camera->requestEventRecording(path)) {
        return;
    }
    const int event_id = recording_model.createDetectionEvent(channel_number, triggered_at);
    event_triggered_at[channel_number - 1] = triggered_at;
    event_shot_count[channel_number - 1] = 0;
    event_ids[channel_number - 1] = event_id;
    if (event_id <= 0) {
        qWarning() << "创建人体侦测事件失败，通道：" << channel_number;
        return;
    }

    qDebug() << "人体侦测事件已入库，事件 ID：" << event_id
             << "通道：" << channel_number;
}

void RecordingController::saveEventSnapshot(int channel_number, const QImage &image, int shot_index,
                                           const QString &picture_save_dir)
{
    if(channel_number < 1 || channel_number > 4){
        return;
    }
    int event_id = event_ids[channel_number - 1];
    QDateTime triggered_at = event_triggered_at[channel_number - 1];
    if(event_id <= 0 || event_shot_count[channel_number - 1] >= 3){
        return;
    }
    if(recording_model.saveEventPicture(event_id, channel_number, image, triggered_at, shot_index, picture_save_dir)){
        qDebug() << "成功";
        ++event_shot_count[channel_number - 1];
    }else{
        qWarning() << "失败";
    }
}
