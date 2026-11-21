#include "widget.h"
#include "model/dbconn.h"
#include "yolo_demo_test/yolodemo.h"
#include <opencv2/highgui.hpp>
#include <QDebug>
#include <QApplication>
#include <QSqlDatabase>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qDebug() << QSqlDatabase::drivers();
    const QString user = "root";
    const QString password = "YOUR_MYSQL_PASSWORD";
    DbConn conn;
    if(!conn.open(user, password)){
        return 1;
    }
    // 测试脚本
    QString sql;
    sql = "SELECT CONNECTION_ID(),(SELECT camera_name FROM camera WHERE camera_id = :cameraId)";
    QVariantMap params;
    for(int cameraId : {1, 2}){
        params.insert(":cameraId", cameraId);
        QSqlQuery query;
        if(!conn.execPrepared(sql, params, query)){
            return 1;
        }
        // 先移动到第一行，读取第一行的各列
        if(!query.next()){
            qDebug() << "查询未返回结果行，cameraId = " << cameraId;
            return 1;
        }
        // 读取当前行
        const auto connectionId = query.value(0).toULongLong();
        const QVariant name = query.value(1);
        qDebug() << "cameraId = " << cameraId << "数量 = " << connectionId;
        if(name.isNull()){
            qDebug() << "未查到摄像头";
        }else{
            qDebug() << "摄像头名称 = " << name.toString();
        }
    }

    return QApplication::exec();
}
