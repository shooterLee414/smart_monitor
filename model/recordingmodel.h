#ifndef RECORDINGMODEL_H
#define RECORDINGMODEL_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QUuid>
#include "cameraworker.h"

class RecordingModel : public QObject
{
    Q_OBJECT
public:
    explicit RecordingModel(QObject *parent = nullptr);
    QString createOutputPath(int channel_number) const;
    void watchCamera(CameraWorker* camera, int channel_number);

signals:
};

#endif // RECORDINGMODEL_H
