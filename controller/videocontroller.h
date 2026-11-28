#ifndef VIDEOCONTROLLER_H
#define VIDEOCONTROLLER_H

#include <QObject>
#include "view/mainwindow.h"
#include "model/videomodel.h"

class videoController : public QObject
{
    Q_OBJECT
public:
    explicit videoController(QObject *parent = nullptr);
    // 发送查询数据库的请求
    void sendRequestSearchDatabase(const QString& time_detail, const QString& source_detail);

private:
    videoModel video_model;

signals:
    // 查询数据库的信号
    void searchDatabase(const QString& time_detail, const QString& source_detail);
    void succeedFindVideo(const QString& video_path, const QVariant position);
};

#endif // VIDEOCONTROLLER_H
