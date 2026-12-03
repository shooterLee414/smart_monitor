#ifndef VIDEOCONTROLLER_H
#define VIDEOCONTROLLER_H

#include <QObject>
#include "view/mainwindow.h"
#include "model/videomodel.h"
#include <QDate>
#include <QTime>

class videoController : public QObject
{
    Q_OBJECT
public:
    explicit videoController(QObject *parent = nullptr, bool motion_only = false);
    // 发送查询数据库的请求
    void sendRequestSearchDatabase(int current_picture_id);
    void handVideoListRequest(const QDate& date, int channel_id, const QTime& start, const QTime& end);
    void handPictureListRequest(const QDate& date, int channel_id, const QTime& start, const QTime& end);
    void loadChannels();
    void loadPictures();
    bool loadEventPictures(int event_id);
    QVariantMap findPlaybackSnapshotSource(const QString& video_path);
    bool saveManualPicture(const QImage& image, int channel_number, const QDateTime& captured_at,
                           const QString& path, int video_id = 0, qint64 position_ms = -1);

private:
    videoModel video_model;
    bool motion_only;

signals:
    // 查询数据库的信号
    void searchDatabase(int current_picture_id);
    void succeedFindVideo(const QString& video_path, const QVariant position, int video_type);
    void videoListReady(const QVariantList& rows);
    void channelsReady(const QVariantList& rows);
    void picturesReady(const QVariantList& rows);
    void relatedVideoLookUpFailed(const QString& message);
};

#endif // VIDEOCONTROLLER_H
