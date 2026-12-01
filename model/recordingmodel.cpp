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

bool RecordingModel::insertCompletedVideo(int channel_number, const QString &path, const QDateTime &started_at, const QDateTime &ended_at, qint64 size, int video_type)
{
    QSqlQuery channel_query;
    const QVariantMap channel_params{{":channel_number", channel_number}};
    const QString channel_sql = "SELECT channel_id "
                                "FROM channel "
                                "WHERE channel_number = :channel_number";
    if(!db.execPrepared(channel_sql, channel_params, channel_query) || !channel_query.next()){
        QMessageBox::warning(nullptr, "警告", "找不到数据库通道");
        return false;
    }
    const int channel_id = channel_query.value(0).toInt();

    if(channel_id <= 0 || path.isEmpty() || size <= 0 || !started_at.isValid() || !ended_at.isValid() || ended_at < started_at){
        return false;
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
    return db.execPrepared(sql, params, query);
}


