#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QLabel>
#include "model/usermodel.h"
#include "controller/logincontroller.h"

class UserModel;
class LoginWindow : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget *parent = nullptr);
    void initLoginWindow();
private:
    DbConn db_conn;
    UserModel user_model;
    LoginController login_control;
    bool register_mode = false;

signals:
    void backRequested();
    void loginRequested(const QString& user_name, const QString& password, const QString& e);
    void loginSucceed(const QString& user_name, int user_id);
    void registerRequested(const QString& user_name, const QString& password, const QString& confirm_password);
};

#endif // LOGINWINDOW_H
