#ifndef DBCONN_H
#define DBCONN_H
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QCryptographicHash>

class DbConn
{
public:
    DbConn();
    ~DbConn();
    bool open(const QString& user, const QString& password);
    // const QSqlDatabase getDb();

private:
    QSqlDatabase db;
};

#endif // DBCONN_H
