#ifndef STORAGECONTROLLER_H
#define STORAGECONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QString>

class StorageController : public QObject
{
    Q_OBJECT
public:
    explicit StorageController(QObject *parent = nullptr);
    void startMonitor(const QString& path, double threshold = 10.0);
    void checkNow();

private:
    QTimer timer;
    QString watch_path;
    double threshold_percent = 10.0;
    bool is_low_space = false;

signals:
    void diskSpaceUpdated(double percent, bool is_low);
    void lowDiskAlert(const QString& message);
};

#endif // STORAGECONTROLLER_H
