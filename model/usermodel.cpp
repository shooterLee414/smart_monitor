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

bool UserModel::verifyLogin(const QString &user_name, const QString &password, int &user_id, bool &lock)
{
    int found_user_id = 0;
    QString stored_password;
    bool user_status = false;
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
        recordFailedPassword(user_id, lock);
        return false;
    }

    const QString reset_sql ="UPDATE `user` "
                             "SET failed_attempts = 0, locked_until = NULL "
                             "WHERE user_id = :user_id AND user_status = 1 "
                             "AND (locked_until IS NULL OR locked_until <= NOW())";

    QVariantMap params;
    params.insert(":user_id", user_id);
    QSqlQuery query;
    if (!db_conn.execPrepared(reset_sql, params, query)) {
        return false;
    }
    // 0 行可能是本来就已经清零，也可能是账号刚被锁定。
    if (query.numRowsAffected() == 0) {
        return queryLoginAccount(user_name, found_user_id, stored_password, user_status, lock) && user_status && !lock;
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

bool UserModel::recordFailedPassword(int user_id, bool& lock)
{
    const QString update_sql = "UPDATE `user` "
                               "SET failed_attempts = IF(locked_until IS NOT NULL, 1, failed_attempts + 1), "
                               "locked_until = IF(failed_attempts >= 3, NOW() + INTERVAL 10 MINUTE, NULL) "
                               "WHERE user_id = :user_id AND user_status = 1 "
                               "AND (locked_until IS NULL OR locked_until <= NOW())";
    QVariantMap params;
    params.insert(":user_id", user_id);
    QSqlQuery query;
    if (!db_conn.execPrepared(update_sql, params, query)) {
        return false;
    }

    const QString select_sql = "SELECT COALESCE(locked_until > NOW(), 0) "
                               "FROM `user` WHERE user_id = :user_id";
    if (!db_conn.execPrepared(select_sql, params, query) || !query.next()) {
        return false;
    }
    lock = query.value(0).toBool();
    return true;
}
