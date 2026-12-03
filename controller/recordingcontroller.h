#ifndef RECORDINGCONTROLLER_H
#define RECORDINGCONTROLLER_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QUuid>
#include <QMessageBox>
#include <QPointer>
#include <array>
#include "model/cameraworker.h"
#include "model/recordingmodel.h"
#include <QImage>

class RecordingController : public QObject
{
    Q_OBJECT
public:
    explicit RecordingController(QObject *parent = nullptr);
    QString setVideoSaveDirectory(const QString& directory);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker *camera, int channel_number);
    void requestEventRecording(int channel_number);

private:
    RecordingModel recording_model;
    std::array<QPointer<CameraWorker>, 4> cameras{};
    std::array<int, 4> event_ids{};
    std::array<QDateTime, 4> event_triggered_at{};
    std::array<int, 4> event_shot_count{};

signals:

public slots:
    void saveEventSnapshot(int channel_number, const QImage& image, int shot_index, const QString& picture_save_dir);
};

#endif // RECORDINGCONTROLLER_H
