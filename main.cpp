#include "model/dbconn.h"
#include "view/mainwindow.h"
#include <QDebug>
#include <QFile>
#include <QApplication>
#include <QSqlDatabase>
#include <QString>
#include "controller/cameracontroller.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFile application_style(":/styles/application.qss");
    if (application_style.open(QIODevice::ReadOnly | QIODevice::Text)) {
        a.setStyleSheet(QString::fromUtf8(application_style.readAll()));
    }
    qDebug() << QSqlDatabase::drivers();
    const QString user = "root";
    const QString password = "YOUR_MYSQL_PASSWORD";
    DbConn conn;
    if(!conn.open(user, password)){
        return 1;
    }

    MainWindow window;
    qDebug() << "[YOLO] 启动预加载成功："<< CameraController::preloadDetectionModel();
    window.setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    window.setFixedSize(1469, 724);
    window.show();

    return QApplication::exec();
}
