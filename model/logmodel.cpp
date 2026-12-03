#include "logmodel.h"
#include <QtCore/qdatetime.h>
#include <QSqlError>

LogModel::LogModel(QObject *parent)
    : QObject{parent}
{}

void LogModel::queryGetLog(const QDateTime& start_at, const QDateTime& end_before, int channel_number, int page)
{
    constexpr int page_size = 20;
    const QString event_tables = " FROM log AS l "
                                 "JOIN log_thing AS e ON e.log_id = l.log_id "
                                 "JOIN channel AS c ON c.channel_id = e.channel_id";
    QString conditions = " WHERE l.log_type = 2 "
                         "AND l.log_time >= :start_at AND l.log_time < :end_before";
    const QString time_format = "yyyy-MM-dd HH:mm:ss";
    QVariantMap params{
        {":start_at", start_at.toString(time_format)},
        {":end_before", end_before.toString(time_format)}
    };
    if (channel_number != 0) {
        conditions += " AND c.channel_number = :channel_number";
        params.insert(":channel_number", channel_number);
    }

    // 总数和本页数据使用同一个事务中的查询结果。
    if (!db.beginTransaction()) {
        return;
    }
    QSqlQuery count_query;
    const QString count_sql = "SELECT COUNT(*)" + event_tables + conditions;
    if (!db.execPrepared(count_sql, params, count_query) || !count_query.next()) {
        db.rollback();
        return;
    }
    const int total_count = count_query.value(0).toInt();
    count_query.finish();
    const int page_count = total_count > 0 ? 1 + (total_count - 1) / page_size : 0;
    page = qBound(1, page, qMax(1, page_count));

    const QString video_join = " LEFT JOIN video AS v ON v.video_id = e.video_id "
                               "AND v.video_status = 1 AND v.video_type = 1";
    const QString sql = "SELECT l.log_id, l.log_time, c.channel_number, e.log_text, v.video_save_path"
                        ", (SELECT COUNT(*) FROM picture AS p WHERE p.event_id = e.log_id) AS picture_count"
                        + event_tables + video_join + conditions
                        + " ORDER BY l.log_time DESC, l.log_id DESC LIMIT :page_size OFFSET :offset";
    params.insert(":page_size", page_size);
    params.insert(":offset", (page - 1) * page_size);
    QSqlQuery query;
    if(!db.execPrepared(sql, params, query)){
        db.rollback();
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
        row["picture_count"] = query.value(5).toInt();
        logs.append(row);
    }
    const bool read_failed = query.lastError().isValid();
    query.finish();
    if (read_failed || !db.commit()) {
        db.rollback();
        return;
    }
    emit detailLogs(logs, page, page_count, total_count);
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

bool LogModel::insertSystemLog(const QString &message)
{
    if(message.trimmed().isEmpty() || !db.beginTransaction()){
        return false;
    }
    QString log_sql = "INSERT INTO log(log_type, log_time) "
                         "VALUES(1, :log_time)";
    const QVariantMap log_params{
        {":log_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")}
    };
    QSqlQuery log_query;
    if(!db.execPrepared(log_sql, log_params, log_query)){
        db.rollback();
        return false;
    }
    const int log_id = log_query.lastInsertId().toInt();
    if(log_id <= 0){
        db.rollback();
        return false;
    }
    // 插子表
    QString system_sql = "INSERT INTO log_system(log_id, log_text) "
                             "VALUES(:log_id, :log_text)";
    const QVariantMap system_params{
        {":log_id", log_id},
        {":log_text", message.trimmed()}
    };
    QSqlQuery system_query;
    if(!db.execPrepared(system_sql, system_params, system_query) || !db.commit()){
        db.rollback();
        return false;
    }
    return true;
}

void LogModel::queryOperationLogs()
{
    const QString sql = "SELECT log_id, user_name, log_time, log_text FROM ("
                        "  SELECT l.log_id, u.user_name, l.log_time, lu.log_text "
                        "  FROM log AS l "
                        "  JOIN log_user AS lu ON lu.log_id = l.log_id "
                        "  JOIN `user` AS u ON u.user_id = lu.user_id "
                        "  WHERE l.log_type = 0 "
                        "  UNION ALL "
                        "  SELECT l.log_id, '系统' AS user_name, l.log_time, ls.log_text "
                        "  FROM log AS l "
                        "  JOIN log_system AS ls ON ls.log_id = l.log_id "
                        "  WHERE l.log_type = 1"
                        ") AS t "
                        "ORDER BY t.log_time DESC, t.log_id DESC";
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

