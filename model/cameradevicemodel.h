#ifndef CAMERADEVICEMODEL_H
#define CAMERADEVICEMODEL_H

#include <QObject>
#include <QCameraDevice>
#include <QList>
#include <QMediaDevices>

class CameraDeviceModel : public QObject
{
    Q_OBJECT
public:
    explicit CameraDeviceModel(QObject *parent = nullptr);
    static QList<QCameraDevice> listCameras();
private:
    QList<QCameraDevice> list_camera;

signals:
    void listCameras(const QList<QCameraDevice> list_camera);
    void cameraInputsChanged();
};

#endif // CAMERADEVICEMODEL_H
