#ifndef CAMERADEVICEMODEL_H
#define CAMERADEVICEMODEL_H

#include <QObject>

class CameraDeviceModel : public QObject
{
    Q_OBJECT
public:
    explicit CameraDeviceModel(QObject *parent = nullptr);

signals:
};

#endif // CAMERADEVICEMODEL_H
