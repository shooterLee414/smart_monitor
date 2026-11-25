#include "usermodel.h"
#include <QVariantMap>
#include <QCryptographicHash>
#include <QDebug>

UserModel::UserModel(DbConn& conn, QObject *parent)
    : QObject{parent}, db_conn{conn}
{}

bool UserModel::queryLoginAccount(const QString &user_name, int &user_id, QString &stored_password, bool& user_status, bool &lock)
{
    const QString sql = "SELECT user_id, user_password, user_status, "
                        "COALESCE(locked_until > NOW(), 0) AS is_locked "
                        "FROM `user` WHERE user_name = :user_name";
    QVariantMap params;
    params.insert(":user_name", user_name);
    // Query 语句
    QSqlQuery query;
    if(!db_conn.execPrepared(sql, params, query)){
        return false;
    }
    if(!query.next()){
        return false;
    }
    // 进行获取
    user_id = query.value(0).toInt();
    stored_password = query.value(1).toString();
    user_status = query.value(2).toBool();
    lock = query.value(3).toBool();
    return true;
}

bool UserModel::verifyLogin(const QString &user_name, const QString &password, int &user_id, bool &wrong_password, bool& lock)
{
    int found_user_id = 0;
    QString stored_password;
    bool user_status = false;
    wrong_password = false;
    lock = false;
    if(!queryLoginAccount(user_name, found_user_id, stored_password, user_status, lock)){
        return false;
    }
    if(!user_status || lock){
        return false;
    }
    user_id = found_user_id;
    const QByteArray md5 = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Md5);
    const QString input_hash = QString::fromLatin1(md5.toHex());
    if(input_hash != stored_password){
        wrong_password = true;
        return false;
    }
    return true;
}

bool UserModel::registerAccount(const QString &user_name, const QString &password, QString& error_message)
{
    const QString sql = "INSERT INTO  `user` (user_name, user_password, user_status, user_online) "
                        "VALUES (:user_name, :password, 1, 0)";
    QVariantMap params;
    params.insert(":user_name", user_name);
    const QByteArray md5 = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Md5);
    const QString input_hash = QString::fromLatin1(md5.toHex());
    params.insert(":password", input_hash);
    QSqlQuery query;
    if(!db_conn.execPrepared(sql, params, query)){
        if (query.lastError().nativeErrorCode() == "1062") {
            error_message = "用户名已存在";
        } else {
            error_message = "注册失败，请重试";
        }
        return false;
    }
    return true;
}

bool UserModel::lockErrorAccount(const QString &user_name)
{
    const QString sql_lock = "UPDATE `user` "
                             "SET locked_until = NOW() + INTERVAL 10 MINUTE "
                             "WHERE user_name = :user_name;";
    QVariantMap params;
    params.insert(":user_name", user_name);
    QSqlQuery query_lock;
    return db_conn.execPrepared(sql_lock, params, query_lock) && query_lock.numRowsAffected() == 1;
}
