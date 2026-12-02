#include "logcontroller.h"

LogController::LogController(QObject *parent)
    : QObject{parent}
{
    connect(&log_model, &LogModel::detailLogs, this, &LogController::sendDetailLogs);
}

void LogController::loadLogs()
{
    log_model.queryGetLog();
}

