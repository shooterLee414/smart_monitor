#include "videomodel.h"
#include <QDebug>
#include <QDateTime>
#include <QFileInfo>

videoModel::videoModel(QObject *parent)
    : QObject{parent}
{
    connect(this, &videoModel::checkOutDatabase, this, &videoModel::checkDatabase);
}

void videoModel::checkDatabase(int current_picture_id){
    if(current_picture_id <= 0){
        return;
    }
    const QString sql = "SELECT v.video_save_path, p.picture_from_video_position, v.video_type "
                        "FROM picture AS p "
                        "JOIN video AS v ON v.video_id = p.video_id "
                        "JOIN channel AS c ON c.channel_id = p.channel_id "
                        "WHERE p.picture_id = :picture_id "
                        "AND v.video_status = 1 ";
    QSqlQuery query;
    const QVariantMap params{{":picture_id", current_picture_id}};
    if(!db.execPrepared(sql, params, query)){
        qDebug() << "查询关联录像失败";
        return;
    }
    if(!query.next()){
        emit relatedVideoLookUpFailed("这张照片没有可回放的关联录像");
        return;
    }
    const QString video_path = query.value(0).toString();
    const QVariant position = query.value(1);
    const int video_type = query.value(2).toInt();
    bool position_ok = false;
    const qint64 position_ms = position.toLongLong(&position_ok);
    if(position.isNull() || !position_ok || position_ms < 0){
        emit relatedVideoLookUpFailed("这张照片没有有效的录像位置");
        return;
    }
    if (!QFileInfo(video_path).isFile()) {
        emit relatedVideoLookUpFailed("关联录像文件不存在");
        return;
    }
    emit sendPathAndPos(video_path, position, video_type);
}

void videoModel::queryVideoList(const QDateTime start_at, const QDateTime end_before, int channel_id, bool motion_only)
{
    QString sql = "SELECT v.video_id, v.channel_id, v.video_start_time, v.video_end_time, v.video_save_path, c.channel_number "
                  "FROM video AS v "
                  "JOIN channel AS c ON c.channel_id = v.channel_id "
                  "WHERE v.video_status = 1 "
                  "AND v.video_start_time < :end_before "
                  "AND v.video_end_time > :start_at";
    const QString format = "yyyy-MM-dd HH:mm:ss";
    QVariantMap params{
        {":start_at", start_at.toString(format)},
        {":end_before", end_before.toString(format)}
    };
    if(channel_id != 0){
        sql += " AND v.channel_id = :channel_id";
        params.insert(":channel_id", channel_id);
    }
    if(motion_only){
        sql += " AND v.video_type = 1";
    }
    sql += " ORDER BY v.video_start_time DESC, v.video_id DESC";
    // 查询
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        qDebug() << "查询列表失败";
        return;
    }
    // 全部发出
    QVariantList rows;
    while(query.next()){
        const QVariantMap row{
            {"video_id", query.value(0)},
            {"channel_id", query.value(1)},
            {"start_time", query.value(2)},
            {"end_time", query.value(3)},
            {"video_path", query.value(4)},
            {"channel_number", query.value(5)}
        };
        rows.append(QVariant::fromValue(row));
    }
    emit videoListReady(rows);
}

void videoModel::queryPictureList(const QDateTime start_at, const QDateTime end_before, int channel_id)
{
    QString sql = "SELECT p.picture_id, c.channel_name, p.picture_capture_time, p.picture_save_path, COALESCE(v.video_type, -1) AS video_type, p.picture_from_video_position "
                  "FROM picture AS p "
                  "JOIN channel AS c ON c.channel_id = p.channel_id "
                  "LEFT JOIN video AS v ON v.video_id = p.video_id "
                  "WHERE 1 = 1";
    QVariantMap params;
    if(start_at.isValid() && end_before.isValid()){
        const QString format = "yyyy-MM-dd HH:mm:ss";
        sql += " AND p.picture_capture_time >= :start_at"
               " AND p.picture_capture_time < :end_before";
        params.insert(":start_at", start_at.toString(format));
        params.insert(":end_before", end_before.toString(format));
    }
    if(channel_id != 0){
        sql += " AND p.channel_id = :channel_id";
        params.insert(":channel_id", channel_id);
    }
    sql += " ORDER BY p.picture_capture_time DESC, p.picture_id DESC";
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        qDebug() << "查询图片失败";
        return;
    }
    QVariantList rows;
    while(query.next()){
        const QVariantMap row{
            {"picture_id", query.value(0)},
            {"channel_name", query.value(1)},
            {"capture_time", query.value(2)},
            {"image_path", query.value(3)},
            {"video_type", query.value(4)},
            {"video_position_ms", query.value(5)}
        };
        rows.append(QVariant::fromValue(row));
    }
    emit picturesReady(rows);
}

void videoModel::queryChannels()
{
    const QString sql = "SELECT channel_id, channel_name "
                    "FROM channel "
                    "ORDER BY channel_id";
    QSqlQuery query;
    if(!db.execPrepared(sql, QVariantMap{}, query)){
        qDebug() << "查询通道失败";
        return;
    }
    QVariantList rows;
    while(query.next()){
        const QVariantMap row{
            {"channel_id", query.value(0)},
            {"channel_name", query.value(1)}
        };
        rows.append(QVariant::fromValue(row));
    }
    qDebug() << "查询到通道数" << rows.size();
    emit channelsReady(rows);
}

void videoModel::queryPictures()
{
    queryPictureList(QDateTime{}, QDateTime{}, 0);
}
