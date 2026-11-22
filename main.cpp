#include "widget.h"
#include "model/dbconn.h"
#include "yolo_demo_test/yolodemo.h"
#include "view/monitormainwindow.h"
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

    MonitorMainWindow window;
    window.resize(960, 600);
    window.show();

    return QApplication::exec();
}
