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
#include <QImage>
#include <QFile>

class RecordingModel : public QObject
{
    Q_OBJECT
public:
    explicit RecordingModel(QObject *parent = nullptr);
    QString setVideoSaveDirectory(const QString& directory);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker* camera, int channel_number, int channel_id);
    int insertCompletedVideo(int channel_number, const QString& path, const QDateTime& started_at, const QDateTime& ended_at, qint64 size, int video_type);
    int createDetectionEvent(int channel_number, const QDateTime& triggered_at);
    bool attachVideoToEvent(int event_id, int video_id);
    bool saveEventPicture(int event_id, int channel_number, const QImage& image, const QDateTime& triggered_at,
                          int shot_index, const QString& picture_save_dir);

private:
    QString video_save_directory;
    DbConn db;
    int findChannelId(int channel_number);

signals:
};

#endif // RECORDINGMODEL_H
