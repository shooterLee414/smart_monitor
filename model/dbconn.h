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
    bool open(const QString& user,
              const QString& password,
              const QString& host = "localhost",
              int port = 3306,
              const QString& database_name = "smart_monitor");
    bool execPrepared(const QString& sql, const QVariantMap& params, QSqlQuery& query);
    // 连接事务窗口
    bool beginTransaction();
    bool commit();
    bool rollback();

private:
    QSqlDatabase db;
};

#endif // DBCONN_H
