#ifndef DBCONN_H
#define DBCONN_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariantMap>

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
