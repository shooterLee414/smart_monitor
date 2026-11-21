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
    const QString user = "user";
    const QString password = "YOUR_MYSQL_PASSWORD";
    DbConn conn;
    if(!conn.open(user, password)){
        return 1;
    }
    return QApplication::exec();
}
