#include "storagecontroller.h"
#include <QStorageInfo>
#include <QApplication>

StorageController::StorageController(QObject *parent)
    : QObject{parent}
{
    connect(&timer, &QTimer::timeout, this, &StorageController::checkNow);
}

void StorageController::startMonitor(const QString &path, double threshold)
{
    watch_path = path.isEmpty() ? qApp->applicationDirPath() : path;
    threshold_percent = threshold;
    checkNow();
    timer.start(30000);
}

void StorageController::checkNow()
{
    // 找到程序所在的磁盘卷
    QStorageInfo storage(watch_path);
    // 读取总容量
    const qint64 total_bytes = storage.bytesTotal();
    if (storage.isValid() && storage.isReady() && total_bytes > 0) {    // 如果可以计算
        // 计算剩余的百分比
        const double percent = 100.0 * storage.bytesAvailable() / total_bytes;
        const bool now_low = (percent <= threshold_percent);
        // 算完发出信号
        emit diskSpaceUpdated(percent, now_low);
        if(now_low && !is_low_space){
            emit lowDiskAlert(QStringLiteral("硬盘空间低（剩余%1%）").arg(percent, 0, 'f', 1));
        }
        is_low_space = now_low;
    }
}
