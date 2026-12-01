#include "recordingmodel.h"

RecordingModel::RecordingModel(QObject *parent)
    : QObject{parent}
{}

QString RecordingModel::createOutputPath(int channel_number) const
{
    if(channel_number < 1 || channel_number > 4){
        return{};
    }
    const QString movies_dir = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation);
    if(movies_dir.isEmpty()){
        return{};
    }
    const QString output_dir = QDir(movies_dir).filePath("smart_monitor/movies");
    if(!QDir().mkpath(output_dir)){
        return{};
    }
    // 建立格式
    const QString time_stamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz");
    const QString unique_id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QString file_name = QStringLiteral("CH_0%1_%2_%3.mp4").arg(channel_number).arg(time_stamp).arg(unique_id);
    return QDir(output_dir).filePath(file_name);
}

int RecordingModel::findChannelId(int channel_number)
{
    const QString sql = "SELECT channel_id FROM channel WHERE channel_number = :channel_number";
    const QVariantMap params{{":channel_number", channel_number}};
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query) || !query.next()){
        return 0;
    }
    return query.value(0).toInt();
}

int RecordingModel::insertCompletedVideo(int channel_number, const QString &path, const QDateTime &started_at, const QDateTime &ended_at, qint64 size, int video_type)
{
    const int channel_id = findChannelId(channel_number);
    if(channel_id <= 0){
        QMessageBox::warning(nullptr, "警告", "找不到数据库通道");
        return 0;
    }

    if(path.isEmpty() || size <= 0 || !started_at.isValid() || !ended_at.isValid() || ended_at < started_at){
        return 0;
    }
    const QString sql = "INSERT INTO video "
                        "(channel_id, video_type, video_status, video_name, video_save_path, video_start_time, video_end_time, video_size) "
                        "VALUES (:channel_id, :video_type, 1, :video_name, :path, :started_at, :ended_at, :size)";
    const QString time_format = "yyyy-MM-dd HH:mm:ss";
    const QVariantMap params{
        {":channel_id", channel_id},
        {":video_type", video_type},
        {":video_name", QFileInfo(path).fileName()},
        {":path", path},
        {":started_at", started_at.toString(time_format)},
        {":ended_at", ended_at.toString(time_format)},
        {":size", size}
    };
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        return 0;
    }
    return query.lastInsertId().toInt();
}

int RecordingModel::createDetectionEvent(int channel_number, const QDateTime &triggered_at)
{
    const int channel_id = findChannelId(channel_number);
    if(channel_id <= 0 || !triggered_at.isValid() || !db.beginTransaction()){
        return 0;
    }
    const QString log_sql = "INSERT INTO log(log_type, log_time) "
                            "VALUES (2, :log_time)";
    const QVariantMap log_params{
        {":log_time", triggered_at.toString("yyyy-MM-dd HH:mm:ss")}
    };
    QSqlQuery log_query;
    if(!db.execPrepared(log_sql, log_params, log_query)){
        db.rollback();
        return 0;
    }
    const int event_id = log_query.lastInsertId().toInt();
    if(event_id <= 0){
        db.rollback();
        return 0;
    }
    // 事件 SQL
    const QString event_sql = "INSERT INTO log_thing (log_id, channel_id, log_text) "
                             "VALUES (:event_id, :channel_id, :log_text)";
    const QVariantMap event_params{
        {":event_id", event_id},
        {":channel_id", channel_id},
        {":log_text", QStringLiteral("人体侦测")}
    };
    QSqlQuery event_query;
    if(!db.execPrepared(event_sql, event_params, event_query) || !db.commit()){
        db.rollback();
        return 0;
    }
    return event_id;
}

bool RecordingModel::attachVideoToEvent(int event_id, int video_id)
{
    const QString sql = "UPDATE log_thing "
                        "SET video_id = :video_id "
                        "WHERE log_id = :event_id AND video_id IS NULL";
    const QVariantMap params{
        {":video_id", video_id},
        {":event_id", event_id}
    };
    QSqlQuery query;
    return db.execPrepared(sql, params, query) && query.numRowsAffected() == 1;
}
