#include "dbconn.h"

DbConn::DbConn() : db(QSqlDatabase::addDatabase("QMYSQL", "smart_monitor_main")) {}

DbConn::~DbConn()
{

} // 将注册 MySQL 驱动放到前面申明函数

bool DbConn::open(const QString &user, const QString &password)
{
    // 连接数据库参数
    db.setHostName("localhost");
    db.setPort(3306);
    db.setUserName(user);
    db.setPassword(password);
    db.setDatabaseName("smart_monitor");
    if(!db.open()){ // 打开失败
        qDebug() << "连接数据库失败：" << db.lastError().text();
        return false;
    }
    qDebug() << "数据库连接成功！";
    return true;
}

const QSqlDatabase DbConn::getDb()
{
    return db;
}
