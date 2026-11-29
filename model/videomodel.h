#ifndef VIDEOMODEL_H
#define VIDEOMODEL_H

#include <QObject>
#include "dbconn.h"
#include <QDateTime>

class videoModel : public QObject
{
    Q_OBJECT
public:
    explicit videoModel(QObject *parent = nullptr);
    // 函数确认数据库是否正确
    void checkDatabase(const QString& time_detail, const QString& source_detail);
    void queryVideoList(const QDateTime start_at, const QDateTime end_before, int channel_id, bool motion_only = false);
    void queryChannels();
    void queryPictures();
private:
    DbConn db;

signals:
    // 用信号接收数据库信息
    void checkOutDatabase(const QString& time_detail, const QString& source_detail);
    // 信号送出位置和路径
    // 补充：可以送出录像类型
    void sendPathAndPos(const QString& video_path, const QVariant postion, int video_type);
    void videoListReady(const QVariantList& rows);
    void channelsReady(const QVariantList& rows);
    void picturesReady(const QVariantList& rows);
};

#endif // VIDEOMODEL_H
