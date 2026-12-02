#include "logmodel.h"
#include <QtCore/qdatetime.h>

LogModel::LogModel(QObject *parent)
    : QObject{parent}
{}

void LogModel::queryGetLog(const QDateTime& start_at, const QDateTime& end_before, int channel_number)
{
    QString sql = "SELECT l.log_id, l.log_time, c.channel_number, e.log_text, "
                  "v.video_save_path "
                  "FROM log AS l "
                  "JOIN log_thing AS e ON e.log_id = l.log_id "
                  "JOIN channel AS c ON c.channel_id = e.channel_id "
                  "LEFT JOIN video AS v ON v.video_id = e.video_id "
                  "AND v.video_status = 1 AND v.video_type = 1 "
                  "WHERE l.log_type = 2 "
                  "AND l.log_time >= :start_at AND l.log_time < :end_before";
    const QString time_format = "yyyy-MM-dd HH:mm:ss";
    QVariantMap params{
        {":start_at", start_at.toString(time_format)},
        {":end_before", end_before.toString(time_format)}
    };
    if (channel_number != 0) {
        sql += " AND c.channel_number = :channel_number";
        params.insert(":channel_number", channel_number);
    }
    sql += " ORDER BY l.log_time DESC, l.log_id DESC";
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        return;
    }
    // 获取
    QVariantList logs;
    while(query.next()){
        QVariantMap row;
        row["log_id"] = query.value(0).toInt();
        row["log_time"] = query.value(1).toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        row["channel_number"] = query.value(2).toInt();
        row["log_text"] = query.value(3).toString();
        row["video_path"] = query.value(4).toString();
        logs.append(row);
    }
    emit detailLogs(logs);
}

bool LogModel::insertOperationLog(int user_id, const QString &action)
{
    if(user_id <= 0 || action.isEmpty() || !db.beginTransaction()){
        return false;
    }
    QString log_sql = "INSERT INTO log (log_type, log_time) "
                      "VALUES (0, :log_time)";
    QSqlQuery log_query;
    const QVariantMap log_params{
        {":log_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")}
    };
    if(!db.execPrepared(log_sql, log_params, log_query)){
        db.rollback();
        return false;
    }
    const int log_id = log_query.lastInsertId().toInt();
    if(log_id <= 0){
        db.rollback();
        return false;
    }
    // 操作
    QSqlQuery operation_query;
    QString operation_sql = "INSERT INTO log_user(user_id, log_id, log_text) "
                  "VALUES(:user_id, :log_id, :log_text)";
    const QVariantMap operation_params{
        {":user_id", user_id},
        {":log_id", log_id},
        {":log_text", action}
    };
    if (!db.execPrepared(operation_sql, operation_params, operation_query) || !db.commit()) {
        db.rollback();
        return false;
    }
    return true;
}

void LogModel::queryOperationLogs()
{
    const QString sql = "SELECT l.log_id, u.user_name, l.log_time, lu.log_text "
                        "FROM log AS l "
                        "JOIN log_user AS lu ON lu.log_id = l.log_id "
                        "JOIN `user` AS u ON u.user_id = lu.user_id "
                        "WHERE l.log_type = 0 "
                        "ORDER BY l.log_time DESC, l.log_id DESC";
    QSqlQuery query;
    if(!db.execPrepared(sql, QVariantMap{}, query)){
        return;
    }
    QVariantList logs;
    while(query.next()){
        QVariantMap row;
        row["log_id"] = query.value(0).toInt();
        row["user_name"] = query.value(1).toString();
        row["log_time"] = query.value(2).toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        row["log_text"] = query.value(3).toString();
        logs.append(row);
    }
    emit operationLogsReady(logs);
}

