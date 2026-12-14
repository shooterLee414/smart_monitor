#include "dbconn.h"
#include <QDebug>
#include <QSqlError>

DbConn::DbConn(){
    const QString connection_name = "smart_monitor_main";
    if (QSqlDatabase::contains(connection_name)) {
        db = QSqlDatabase::database(connection_name, false);
    } else {
        db = QSqlDatabase::addDatabase("QMYSQL", connection_name);
    }
}

DbConn::~DbConn()
{

} // 将注册 MySQL 驱动放到前面申明函数

bool DbConn::open(const QString &user,
                  const QString &password,
                  const QString &host,
                  int port,
                  const QString &database_name)
{
    // 连接数据库参数
    db.setHostName(host);
    db.setPort(port);
    db.setUserName(user);
    db.setPassword(password);
    db.setDatabaseName(database_name);
    if(!db.open()){ // 打开失败
        qDebug() << "连接数据库失败：" << db.lastError().text();
        return false;
    }
    qDebug() << "数据库连接成功！";
    return true;
}

bool DbConn::execPrepared(const QString &sql, const QVariantMap &params, QSqlQuery &query)  // 调用该函数可以直接处理 SQL 语句
{
    // 先检测数据库有没有正常连接
    if(!db.isOpen()){
        return false;
    }
    // 接下来对 SQL 进行编译
    // 先建立连接，并检测是否可行
    query = QSqlQuery(db);
    if(!query.prepare(sql)){
        qDebug() << "准备 SQL 失败：" << query.lastError().text();
        return false;
    }
    // 文档参考：https://doc.qt.io/qt-6/qvariant.html#details
    // 插入我想要的参数
    for(auto it = params.cbegin(); it != params.cend(); ++it){
        query.bindValue(it.key(), it.value());
    }
    // 执行 SQL
    if(!query.exec()){
        qDebug() << "执行 SQL 失败：" << query.lastError().text();
        return false;
    }
    return true;
}

bool DbConn::beginTransaction()
{
    return db.transaction();
}

bool DbConn::commit()
{
    return db.commit();
}

bool DbConn::rollback()
{
    return db.rollback();
}

