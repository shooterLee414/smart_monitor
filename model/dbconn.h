#ifndef DBCONN_H
#define DBCONN_H
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariantMap>
#include <QCryptographicHash>

class DbConn
{
public:
    DbConn();
    ~DbConn();
    bool open(const QString& user, const QString& password);
    bool execPrepared(const QString& sql, const QVariantMap& params, QSqlQuery& query);

private:
    QSqlDatabase db;
};

#endif // DBCONN_H
