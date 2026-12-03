#include "recordingmodel.h"
#include <QDir>

RecordingModel::RecordingModel(QObject *parent)
    : QObject{parent}
{
    setVideoSaveDirectory(QString());
}

QString RecordingModel::setVideoSaveDirectory(const QString &directory)
{
    video_save_directory = directory.trimmed();
    if (!video_save_directory.isEmpty()) {
        video_save_directory = QDir(video_save_directory).absolutePath();
    } else {
        const QString movies_dir = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation);
        if (!movies_dir.isEmpty()) {
            video_save_directory = QDir(movies_dir).filePath("smart_monitor/movies");
            QDir().mkpath(video_save_directory);
        }
    }
    return video_save_directory;
}

QString RecordingModel::createOutputPath(int channel_number) const
{
    if(channel_number < 1 || channel_number > 4){
        return{};
    }
    if(video_save_directory.isEmpty() || !QDir().mkpath(video_save_directory)){
        return{};
    }
    // 建立格式
    const QString time_stamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz");
    const QString unique_id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QString file_name = QStringLiteral("CH_0%1_%2_%3.mp4").arg(channel_number).arg(time_stamp).arg(unique_id);
    return QDir(video_save_directory).filePath(file_name);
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
    const int video_id = query.lastInsertId().toInt();
    if (video_id > 0 && video_type == 0) {
        const QString bind_sql = "UPDATE picture "
                                 "SET video_id = :video_id, "
                                 "    picture_from_video_position = TIMESTAMPDIFF(SECOND, :started_at, picture_capture_time) * 1000 "
                                 "WHERE channel_id = :channel_id "
                                 "  AND video_id IS NULL "
                                 "  AND picture_type = 0 "
                                 "  AND picture_capture_time >= :started_at "
                                 "  AND picture_capture_time <= :ended_at";
        const QVariantMap bind_params{
            {":video_id", video_id},
            {":channel_id", channel_id},
            {":started_at", started_at.toString(time_format)},
            {":ended_at", ended_at.toString(time_format)}
        };
        QSqlQuery bind_query;
        db.execPrepared(bind_sql, bind_params, bind_query);
    }
    return video_id;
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
    if(!db.beginTransaction()){
        return false;
    }
    const QString sql = "UPDATE log_thing "
                        "SET video_id = :video_id "
                        "WHERE log_id = :event_id AND video_id IS NULL";
    const QVariantMap params{
        {":video_id", video_id},
        {":event_id", event_id}
    };
    QSqlQuery query;
    if (!db.execPrepared(sql, params, query) || query.numRowsAffected() != 1){
        db.rollback();
        return false;
    }
    const QString pic_sql = "UPDATE picture "
                            "SET video_id = :video_id "
                            "WHERE event_id = :event_id AND video_id IS NULL";
    QSqlQuery pic_query;
    if (!db.execPrepared(pic_sql, params, pic_query) || !db.commit()) {
        db.rollback();
        return false;
    }
    return true;
}

bool RecordingModel::saveEventPicture(int event_id, int channel_number, const QImage &image, const QDateTime &triggered_at,
                                      int shot_index, const QString &picture_save_dir)
{
    // 先做参数测验
    if(event_id <= 0 || channel_number < 1 || channel_number > 4 || image.isNull() || !triggered_at.isValid() || shot_index > 3 || shot_index < 1){
        return false;
    }
    int channel_id = findChannelId(channel_number);
    if(channel_id <= 0){
        return false;
    }
    // 准备文件夹
    QString dir_path = picture_save_dir;
    if (dir_path.isEmpty()) {
        const QString pictures_dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
        if (pictures_dir.isEmpty()) {
            return false;
        }
        dir_path = QDir(pictures_dir).filePath("image/abnormal");
    }
    if(!QDir().mkpath(dir_path)){
        return false;
    }
    // 完整照片路径
    const QString file_name = QStringLiteral("abnormal_CH0%1_%2_%3.jpg").arg(channel_number).arg(triggered_at.toString("yyyyMMddHHmmss")).arg(shot_index);
    const QString full_path = QDir(dir_path).absoluteFilePath(file_name);
    if(!image.save(full_path, "JPEG")){
        return false;
    }
    // 取照片大小
    QFileInfo info(full_path);
    const qint64 size = info.size();
    if(size <= 0){
        return false;
    }
    // SQL + params + execPrepared
    QString save_sql = "INSERT INTO picture(event_id, channel_id, picture_type, picture_name, picture_save_path, picture_save_time, picture_capture_time, picture_size, picture_from_video_position) "
                       "VALUES(:event_id, :channel_id, :picture_type, :picture_name, :picture_save_path, :picture_save_time, :picture_capture_time, :picture_size, :picture_from_video_position)";
    QVariantMap save_params{
        {":event_id", event_id},
        {":channel_id", channel_id},
        {":picture_type", 1},
        {":picture_name", file_name},
        {":picture_save_path", full_path},
        {":picture_save_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")},
        {":picture_capture_time", triggered_at.toString("yyyy-MM-dd HH:mm:ss")},
        {":picture_size", size},
        {":picture_from_video_position", static_cast<qint64>((shot_index - 1) * 300)}
    };
    QSqlQuery save_query;
    if(!db.execPrepared(save_sql, save_params, save_query) || save_query.numRowsAffected() != 1){
        QFile::remove(full_path);
        return false;
    }
    return true;
}
