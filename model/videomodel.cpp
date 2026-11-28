#include "videomodel.h"
#include <QDebug>
#include <QDateTime>

videoModel::videoModel(QObject *parent)
    : QObject{parent}
{
    connect(this, &videoModel::checkOutDatabase, this, &videoModel::checkDatabase);
}

void videoModel::checkDatabase(const QString &time_detail, const QString &source_detail)
{
    qDebug() << "Model 收到的抓拍时间" << time_detail;
    if(!QDateTime::fromString(time_detail, "yyyy-MM-dd HH:mm:ss").isValid()){
        qDebug() << "抓拍时间需要包含日期" << time_detail;
        return;
    }
    const QString sql = "SELECT v.video_save_path, p.picture_from_video_position "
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
    if(query.next()){
        qDebug() << "同一个时间和通道匹配多张照片";
        return;
    }
    if(position.isNull()){
        qDebug() << "图片没有记录片内位置";
        return;
    }
    emit sendPathAndPos(video_path, position);
}
