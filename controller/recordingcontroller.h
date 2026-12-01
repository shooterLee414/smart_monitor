#ifndef RECORDINGCONTROLLER_H
#define RECORDINGCONTROLLER_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QUuid>
#include <QMessageBox>
#include "model/cameraworker.h"
#include "model/recordingmodel.h"

class RecordingController : public QObject
{
    Q_OBJECT
public:
    explicit RecordingController(QObject *parent = nullptr);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker *camera, int channel_number);

private:
    RecordingModel recording_model;

signals:
};

#endif // RECORDINGCONTROLLER_H
