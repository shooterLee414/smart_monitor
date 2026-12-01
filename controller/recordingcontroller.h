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

class RecordingController : public QObject
{
    Q_OBJECT
public:
    explicit RecordingController(QObject *parent = nullptr);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker *camera, int channel_number);
    void requestEventRecording(int channel_number);

private:
    RecordingModel recording_model;
    std::array<QPointer<CameraWorker>, 4> cameras{};
    std::array<int, 4> event_ids{};

signals:
};

#endif // RECORDINGCONTROLLER_H
