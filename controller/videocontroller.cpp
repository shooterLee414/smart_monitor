#include "videocontroller.h"
#include <QDebug>


videoController::videoController(QObject *parent, bool motion_only)
    : QObject{parent}, motion_only{motion_only}
{
    connect(this, &videoController::searchDatabase, &video_model, &videoModel::checkOutDatabase);
    connect(&video_model, &videoModel::sendPathAndPos, this, [this](const QString& video_path, const QVariant& position, int video_type){
        qDebug() << "Controller 收到录像" << video_path << position.toLongLong();
        emit succeedFindVideo(video_path, position, video_type);
    });
    connect(&video_model, &videoModel::videoListReady, this, &videoController::videoListReady);
    connect(&video_model, &videoModel::channelsReady, this, &videoController::channelsReady);
    connect(&video_model, &videoModel::picturesReady, this, &videoController::picturesReady);
    connect(&video_model, &videoModel::relatedVideoLookUpFailed, this, &videoController::relatedVideoLookUpFailed);
}

void videoController::sendRequestSearchDatabase(int current_picture_id)
{
    emit searchDatabase(current_picture_id);
}

void videoController::handVideoListRequest(const QDate &date, int channel_id, const QTime &start, const QTime &end)
{
    const QDateTime start_at(date, start);
    const QDateTime end_before = QDateTime(date, end).addSecs(60);
    if(start > end || !start_at.isValid() || !end_before.isValid()){
        qDebug() << "录像的查询时间无效";
        return;
    }
    qDebug() << "录像的查询区间" << start_at << end_before << channel_id;
    video_model.queryVideoList(start_at, end_before, channel_id, motion_only);
}

void videoController::handPictureListRequest(const QDate &date, int channel_id, const QTime &start, const QTime &end)
{
    const QDateTime start_at(date, start);
    const QDateTime end_before = QDateTime(date, end).addSecs(60);
    if(start > end || !start_at.isValid() || !end_before.isValid()){
        qDebug() << "录像的查询时间无效";
        return;
    }
    qDebug() << "录像的查询区间" << start_at << end_before << channel_id;
    video_model.queryPictureList(start_at, end_before, channel_id);
}

void videoController::loadChannels()
{
    video_model.queryChannels();
}

void videoController::loadPictures()
{
    video_model.queryPictures();
}

bool videoController::loadEventPictures(int event_id)
{
    return event_id > 0 && video_model.queryPictureList(QDateTime{}, QDateTime{}, 0, event_id);
}

QVariantMap videoController::findPlaybackSnapshotSource(const QString& video_path)
{
    return video_model.findPlaybackSnapshotSource(video_path);
}

bool videoController::saveManualPicture(const QImage& image, int channel_number, const QDateTime& captured_at,
                                        const QString& path, int video_id, qint64 position_ms)
{
    return video_model.saveManualPicture(image, channel_number, captured_at, path, video_id, position_ms);
}
