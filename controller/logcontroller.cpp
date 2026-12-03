#include "logcontroller.h"

LogController::LogController(QObject *parent)
    : QObject{parent}
{
    connect(&log_model, &LogModel::detailLogs, this, &LogController::sendDetailLogs);
    connect(&log_model, &LogModel::operationLogsReady, this, &LogController::sendOperationLogs);

}

void LogController::loadLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end, int page)
{
    const QDateTime start_at(date, start);
    const QDateTime end_before = QDateTime(date, end).addSecs(60);
    log_model.queryGetLog(start_at, end_before, channel_number, page);
}

void LogController::recordOperation(int user_id, const QString &action)
{
    if (!log_model.insertOperationLog(user_id, action)) {
        qWarning() << "操作日志写入失败：" << user_id << action;
    }
}

void LogController::recordSystemLog(const QString &message)
{
    if (!log_model.insertSystemLog(message)) {
        qWarning() << "系统日志写入失败：" << message;
    }
}

void LogController::loadOperationLogs()
{
    log_model.queryOperationLogs();
}

