#include "videocontroller.h"
#include <QDebug>

videoController::videoController(QObject *parent)
    : QObject{parent}
{
    connect(this, &videoController::searchDatabase, &video_model, &videoModel::checkOutDatabase);
    connect(&video_model, &videoModel::sendPathAndPos, this, [this](const QString& video_path, const QVariant& position){
        qDebug() << "Controller 收到录像" << video_path << position.toLongLong();
        emit succeedFindVideo(video_path, position);
    });
}

void videoController::sendRequestSearchDatabase(const QString& time_detail, const QString& source_detail)
{
    qDebug() << time_detail << source_detail;
    emit searchDatabase(time_detail, source_detail);
}
