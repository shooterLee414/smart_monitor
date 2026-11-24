#include "usermodel.h"
#include <QVariantMap>

UserModel::UserModel(DbConn& conn, QObject *parent)
    : QObject{parent}, db_conn{conn}
{}

bool UserModel::queryLoginAccount(const QString &user_name, int &user_id, QString &stored_password, bool &user_status)
{
    const QString sql = "SELECT user_id, user_password, user_status"
                        "FROM 'user' WHERE user_name = :user_name";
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
    return true;
}
