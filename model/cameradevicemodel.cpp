#include "cameradevicemodel.h"

CameraDeviceModel::CameraDeviceModel(QObject *parent)
    : QObject{parent}
{
    auto* media_devices = new QMediaDevices(this);
    connect(media_devices, &QMediaDevices::videoInputsChanged, this, &CameraDeviceModel::cameraInputsChanged);
}

QList<QCameraDevice> CameraDeviceModel::listCameras()
{
    return QMediaDevices::videoInputs();
}
