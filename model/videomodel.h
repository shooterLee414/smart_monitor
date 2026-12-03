#ifndef VIDEOMODEL_H
#define VIDEOMODEL_H

#include <QObject>
#include "dbconn.h"
#include <QDateTime>
#include <QImage>

class videoModel : public QObject
{
    Q_OBJECT
public:
    explicit videoModel(QObject *parent = nullptr);
    // 函数确认数据库是否正确
    void checkDatabase(int current_picture_id);
    void queryVideoList(const QDateTime start_at, const QDateTime end_before, int channel_id, bool motion_only = false);
    bool queryPictureList(const QDateTime start_at, const QDateTime end_before, int channel_id, int event_id = 0);
    void queryChannels();
    void queryPictures();
    QVariantMap findPlaybackSnapshotSource(const QString& video_path);
    bool saveManualPicture(const QImage& image, int channel_number, const QDateTime& captured_at,
                           const QString& path, int video_id = 0, qint64 position_ms = -1);
private:
    DbConn db;

signals:
    // 用信号接收数据库信息
    void checkOutDatabase(int current_picture_id);
    // 信号送出位置和路径
    // 补充：可以送出录像类型
    void sendPathAndPos(const QString& video_path, const QVariant& position, int video_type);
    void videoListReady(const QVariantList& rows);
    void channelsReady(const QVariantList& rows);
    void picturesReady(const QVariantList& rows);
    void relatedVideoLookUpFailed(const QString& message);
};

#endif // VIDEOMODEL_H
