#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <QObject>
#include "model/usermodel.h"

class LoginController : public QObject
{
    Q_OBJECT
public:
    explicit LoginController(UserModel& model, QObject *parent = nullptr);

private:
    UserModel& user_model;

signals:
    void loginFailed(const QString& message);
    void loginSucceed(int user_id);

public slots:
    void checkAccount(const QString& user_name, const QString& password);
};


#endif // LOGINCONTROLLER_H
