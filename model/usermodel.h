#ifndef USERMODEL_H
#define USERMODEL_H

#include <QObject>
#include "dbconn.h"
#include <QSqlError>
#include <QHash>

// 封装按账号名查找用户的 SQL
// 封装密码验证
class UserModel : public QObject
{
    Q_OBJECT
public:
    explicit UserModel(DbConn& conn, QObject *parent = nullptr);
    bool queryLoginAccount(const QString& user_name, int& user_id, QString& stored_password, bool& user_status, bool& lock);
    bool verifyLogin(const QString& user_name, const QString& password, int& user_id, bool &wrong_password, bool& lock);
    bool registerAccount(const QString& user_name, const QString& password, QString& error_message);
    bool lockErrorAccount(const QString& user_name);
    QHash<int, bool> account_lock;

private:
    DbConn& db_conn;


signals:
};

#endif // USERMODEL_H
