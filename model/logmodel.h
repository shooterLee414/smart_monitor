#ifndef LOGMODEL_H
#define LOGMODEL_H

#include <QObject>
#include "dbconn.h"
#include <QDateTime>

class LogModel : public QObject
{
    Q_OBJECT
public:
    explicit LogModel(QObject *parent = nullptr);
    void queryGetLog(const QDateTime& start_at, const QDateTime& end_before, int channel_number, int page);
    bool insertOperationLog(int user_id, const QString& action);
    bool insertSystemLog(const QString& message);
    void queryOperationLogs();

private:
    DbConn db;

signals:
    void detailLogs(QVariantList logs, int page, int page_count, int total_count);
    void operationLogsReady(QVariantList logs);
};

#endif // LOGMODEL_H
