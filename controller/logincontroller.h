#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <QObject>
#include "model/usermodel.h"
#include <QString>
#include <QHash>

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
    bool checkStandard(const QString& message);
    QHash<int, int> failed_attempt; // 用 Hash 去让 user_id/user_name 跟他们尝试的次数一一对应，生命周期和方法合适

signals:
    void loginFailed(const QString& message);
    void loginSucceed(int user_id);
    void captchaChanged(const QString& code);
    void succeedLoginDetail(const QString& user_name);
    void registerFailed(const QString& message);
    void registerSucceed();
    void lockAccount(const QString& user_name);

public slots:
    void checkAccount(const QString& user_name, const QString& password, const QString& captcha);
    void checkRegister(const QString& user_name, const QString& password, const QString confirm_password);
};


#endif // LOGINCONTROLLER_H
