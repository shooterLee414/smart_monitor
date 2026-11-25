#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <QObject>
#include "model/usermodel.h"

class LoginController : public QObject
{
    Q_OBJECT
public:
    explicit LoginController(UserModel& model, QObject *parent = nullptr);
    QString currentCaptcha() const;
    void refreshCaptcha();

private:
    UserModel& user_model;
    QString generateCaptcha() const;
    QString captcha_code;

signals:
    void loginFailed(const QString& message);
    void loginSucceed(int user_id);
    void captchaChanged(const QString& code);
    void succeedLoginDetail(const QString& user_name);

public slots:
    void checkAccount(const QString& user_name, const QString& password, const QString& captcha);
};


#endif // LOGINCONTROLLER_H
