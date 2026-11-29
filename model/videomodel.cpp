#include "videomodel.h"
#include <QDebug>
#include <QDateTime>

videoModel::videoModel(QObject *parent)
    : QObject{parent}
{
    connect(this, &videoModel::checkOutDatabase, this, &videoModel::checkDatabase);
}

void videoModel::checkDatabase(const QString &time_detail, const QString &source_detail){
    qDebug() << "Model 收到的抓拍时间" << time_detail;
    if(!QDateTime::fromString(time_detail, "yyyy-MM-dd HH:mm:ss").isValid()){
        qDebug() << "抓拍时间需要包含日期" << time_detail;
        return;
    }
    const QString sql = "SELECT v.video_save_path, p.picture_from_video_position, v.video_type "
                        "FROM picture AS p "
                        "JOIN video AS v ON v.video_id = p.video_id "
                        "JOIN channel AS c ON c.channel_id = p.channel_id "
                        "WHERE p.picture_capture_time = :capture_time "
                        "AND c.channel_name = :channel_name "
                        "LIMIT 2";
    QSqlQuery query;
    const QVariantMap params{
        {":capture_time", time_detail},
        {":channel_name", source_detail}
    };
    if(!db.execPrepared(sql, params, query)){
        qDebug() << "查询关联录像失败";
        return;
    }
    if(!query.next()){
        qDebug() << "没有找到关联录像" << time_detail << source_detail;
        return;
    }
    const QString video_path = query.value(0).toString();
    const QVariant position = query.value(1);
    const int video_type = query.value(2).toInt();
    if(query.next()){
        qDebug() << "同一个时间和通道匹配多张照片";
        return;
    }
    if(position.isNull()){
        qDebug() << "图片没有记录片内位置";
        return;
    }
    emit sendPathAndPos(video_path, position, video_type);
}

void videoModel::queryVideoList(const QDateTime start_at, const QDateTime end_before, int channel_id, bool motion_only)
{
    QString sql = "SELECT v.video_id, v.channel_id, v.video_start_time, v.video_end_time, v.video_save_path "
                  "FROM video AS v "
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
        };
        rows.append(QVariant::fromValue(row));
    }
    emit videoListReady(rows);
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
    // SQL 查询
    const QString sql = "SELECT p.picture_id, c.channel_name, p.picture_capture_time, p.picture_save_path "
                        "FROM picture AS p "
                        "JOIN channel AS c ON c.channel_id = p.channel_id "
                        "ORDER BY p.picture_capture_time DESC, p.picture_id DESC "
                        "LIMIT 9";
    QSqlQuery query;
    if(!db.execPrepared(sql, QVariantMap{}, query)){
        qDebug() << "查询图片失败";
        return;
    }
    // 插入
    QVariantList rows;
    while(query.next()){
        const QVariantMap row{
            {"picture_id", query.value(0)},
            {"channel_name", query.value(1)},
            {"capture_time", query.value(2)},
            {"image_path", query.value(3)}
        };
        rows.append(QVariant::fromValue(row));
    }
    // 查询
    qDebug() << "查询到图片数量" << rows.size();
    if(!rows.isEmpty()){
        qDebug() << "第一张图片 ID" << rows.first().toMap().value("picture_id").toInt();
    }
    emit picturesReady(rows);
}
