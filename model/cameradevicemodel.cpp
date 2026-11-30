#include "cameradevicemodel.h"

CameraDeviceModel::CameraDeviceModel(QObject *parent)
    : QObject{parent}
{
}

QList<QCameraDevice> CameraDeviceModel::listCameras()
{
    return QMediaDevices::videoInputs();
}
