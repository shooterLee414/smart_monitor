#ifndef LOGCONTROLLER_H
#define LOGCONTROLLER_H

#include <QObject>
#include "model/logmodel.h"

class LogController : public QObject
{
    Q_OBJECT
public:
    explicit LogController(QObject *parent = nullptr);
    void loadLogs(const QDate& date, int channel_number, const QTime& start, const QTime& end);

private:
    LogModel log_model;

signals:
    void sendDetailLogs(QVariantList logs);
};

#endif // LOGCONTROLLER_H
