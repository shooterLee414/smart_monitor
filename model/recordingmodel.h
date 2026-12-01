#ifndef RECORDINGMODEL_H
#define RECORDINGMODEL_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QUuid>
#include <QVariantMap>
#include "cameraworker.h"
#include "dbconn.h"

class RecordingModel : public QObject
{
    Q_OBJECT
public:
    explicit RecordingModel(QObject *parent = nullptr);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker* camera, int channel_number, int channel_id);
    bool insertCompletedVideo(int channel_number, const QString& path, const QDateTime& started_at, const QDateTime& ended_at, qint64 size, int video_type);

private:
    DbConn db;

signals:
};

#endif // RECORDINGMODEL_H
