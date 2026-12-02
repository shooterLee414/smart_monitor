#include "logcontroller.h"

LogController::LogController(QObject *parent)
    : QObject{parent}
{
    connect(&log_model, &LogModel::detailLogs, this, &LogController::sendDetailLogs);
}

void LogController::loadLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end)
{
    const QDateTime start_at(date, start);
    const QDateTime end_before = QDateTime(date, end).addSecs(60);
    log_model.queryGetLog(start_at, end_before, channel_number);
}

