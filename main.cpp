#include "model/dbconn.h"
#include "view/mainwindow.h"
#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QSettings>
#include <QSqlDatabase>
#include <QString>
#include "controller/cameracontroller.h"

namespace {
QString readConfigValue(const QSettings &settings,
                        const QString &ini_key,
                        const char *env_name,
                        const QString &default_value = QString())
{
    const QString env_value = qEnvironmentVariable(env_name).trimmed();
    if (!env_value.isEmpty()) {
        return env_value;
    }
    const QString ini_value = settings.value(ini_key).toString().trimmed();
    return ini_value.isEmpty() ? default_value : ini_value;
}
} // namespace

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFile application_style(":/styles/application.qss");
    if (application_style.open(QIODevice::ReadOnly | QIODevice::Text)) {
        a.setStyleSheet(QString::fromUtf8(application_style.readAll()));
    }
    qDebug() << QSqlDatabase::drivers();

    QSettings settings("config.ini", QSettings::IniFormat);
    const QString host = readConfigValue(settings, "mysql/host", "SMART_MONITOR_DB_HOST", "localhost");
    const int port = readConfigValue(settings, "mysql/port", "SMART_MONITOR_DB_PORT", "3306").toInt();
    const QString user = readConfigValue(settings, "mysql/user", "SMART_MONITOR_DB_USER", "root");
    const QString password = readConfigValue(settings, "mysql/password", "SMART_MONITOR_DB_PASSWORD");
    const QString database_name = readConfigValue(settings, "mysql/database", "SMART_MONITOR_DB_NAME", "smart_monitor");

    if (password.isEmpty()) {
        qCritical() << "Missing MySQL password. Copy config.example.ini to config.ini "
                       "or set SMART_MONITOR_DB_PASSWORD before launching.";
        return 1;
    }

    DbConn conn;
    if (!conn.open(user, password, host, port > 0 ? port : 3306, database_name)) {
        return 1;
    }

    MainWindow window;
    window.setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    window.setFixedSize(1469, 724);
    window.show();

    return QApplication::exec();
}
