#ifndef LOGMODEL_H
#define LOGMODEL_H

#include <QObject>
#include "dbconn.h"

class LogModel : public QObject
{
    Q_OBJECT
public:
    explicit LogModel(QObject *parent = nullptr);
    void queryGetLog();

private:
    DbConn db;

signals:
    void detailLogs(QVariantList logs);
};

#endif // LOGMODEL_H
