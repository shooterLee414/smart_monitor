#ifndef LOGCONTROLLER_H
#define LOGCONTROLLER_H

#include <QObject>
#include "model/logmodel.h"
#include <QDebug>

class LogController : public QObject
{
    Q_OBJECT
public:
    explicit LogController(QObject *parent = nullptr);
    void loadLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end, int page);
    void recordOperation(int user_id, const QString& action);
    void recordSystemLog(const QString& message);
    void loadOperationLogs();

private:
    LogModel log_model;

signals:
    void sendDetailLogs(QVariantList logs, int page, int page_count, int total_count);
    void sendOperationLogs(QVariantList logs);
};

#endif // LOGCONTROLLER_H
