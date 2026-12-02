#include "logmodel.h"
#include <QtCore/qdatetime.h>

LogModel::LogModel(QObject *parent)
    : QObject{parent}
{}

void LogModel::queryGetLog(const QDateTime& start_at, const QDateTime& end_before, int channel_number)
{
    QString sql = "SELECT l.log_id, l.log_time, c.channel_number, e.log_text "
                        "FROM log AS l "
                        "JOIN log_thing AS e ON e.log_id = l.log_id "
                        "JOIN channel AS c ON c.channel_id = e.channel_id "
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
        logs.append(row);
    }
    emit detailLogs(logs);
}

