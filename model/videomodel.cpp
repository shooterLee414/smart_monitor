#include "videomodel.h"
#include <QDebug>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QSqlError>
#include <QTemporaryFile>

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

bool videoModel::queryPictureList(const QDateTime start_at, const QDateTime end_before, int channel_id, int event_id)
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
    if (event_id > 0) {
        sql += " AND p.event_id = :event_id";
        params.insert(":event_id", event_id);
    }
    sql += " ORDER BY p.picture_capture_time DESC, p.picture_id DESC";
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        qDebug() << "查询图片失败";
        return false;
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
    if (query.lastError().isValid()) {
        return false;
    }
    emit picturesReady(rows);
    return true;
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
    const QDate today = QDate::currentDate();
    const QDateTime start_at(today, QTime(0, 0));
    const QDateTime end_before(today.addDays(1), QTime(0, 0));
    queryPictureList(start_at, end_before, 0);
}

QVariantMap videoModel::findPlaybackSnapshotSource(const QString& video_path)
{
    const QString sql = "SELECT v.video_id, c.channel_number, v.video_start_time "
                        "FROM video AS v JOIN channel AS c ON v.channel_id = c.channel_id "
                        "WHERE v.video_save_path = :video_path AND v.video_status = 1 "
                        "ORDER BY v.video_id DESC LIMIT 1";
    QSqlQuery query;
    if (!db.execPrepared(sql, {{":video_path", video_path}}, query) || !query.next()) {
        return {};
    }
    return {{"video_id", query.value(0)}, {"channel_number", query.value(1)}, {"start_time", query.value(2)}};
}

bool videoModel::saveManualPicture(const QImage& image, int channel_number, const QDateTime& captured_at,
                                   const QString& path, int video_id, qint64 position_ms)
{
    const QFileInfo destination(path);
    const QString suffix = destination.suffix().toLower();
    if (image.isNull() || channel_number <= 0 || !captured_at.isValid() ||
        (suffix != "jpg" && suffix != "jpeg") || video_id < 0 || position_ms < -1 ||
        ((video_id > 0) != (position_ms >= 0))) {
        return false;
    }

    // 在目标目录写临时文件，完整编码后再改名。改名不会覆盖已有文件。
    QTemporaryFile file(destination.dir().filePath(".smart-monitor-capture-XXXXXX"));
    if (!file.open() || !image.save(&file, "JPEG") || !file.flush()) {
        return false;
    }
    const qint64 size = file.size();
    file.close();
    const QString absolute_path = destination.absoluteFilePath();
    if (!file.rename(absolute_path)) {
        return false;
    }

    const QString sql = "INSERT INTO picture (channel_id, picture_type, picture_name, picture_save_path, "
                        "picture_save_time, picture_capture_time, picture_size, video_id, picture_from_video_position) "
                        "SELECT c.channel_id, 0, :name, :path, :saved_at, :captured_at, :size, v.video_id, "
                        "NULLIF(:position_ms, -1) "
                        "FROM channel AS c LEFT JOIN video AS v ON v.video_id = :video_id "
                        "AND v.channel_id = c.channel_id AND v.video_status = 1 "
                        "WHERE c.channel_number = :channel_number AND (:video_id = 0 OR v.video_id IS NOT NULL)";
    const QString time_format = "yyyy-MM-dd HH:mm:ss";
    const QVariantMap params{
        {":name", destination.fileName()},
        {":path", absolute_path},
        {":saved_at", QDateTime::currentDateTime().toString(time_format)},
        {":captured_at", captured_at.toString(time_format)},
        {":size", size},
        {":channel_number", channel_number},
        {":video_id", video_id},
        {":position_ms", position_ms}
    };
    QSqlQuery query;
    if (!db.execPrepared(sql, params, query) || query.numRowsAffected() != 1) {
        return false;
    }
    // 登记成功后保留文件。失败时只清理本次抓拍生成的文件。
    file.setAutoRemove(false);
    return true;
}
