#include "logincontroller.h"
#include <QRandomGenerator>

LoginController::LoginController(UserModel& model, QObject *parent) : QObject{parent}, user_model{model}
{
    captcha_code = generateCaptcha();
}

QString LoginController::generateCaptcha() const
{
    const QString chars = "23456789ABCDEFGHJKLMNPQRSTUVWXYZ";
    QString code;
    for(int i = 0; i < 4; i++){
        int index = QRandomGenerator::global()->bounded(chars.length());
        code.append(chars.at(index));
    }

    return code;
}

QString LoginController::currentCaptcha() const
{
    return captcha_code;
}

void LoginController::refreshCaptcha()
{
    captcha_code = generateCaptcha();
    emit captchaChanged(captcha_code);
}

void LoginController::checkAccount(const QString &user_name, const QString &password, const QString& captcha)
{
    if(user_name.isEmpty() || password.isEmpty()){
        refreshCaptcha();
        emit loginFailed("账号或密码不能为空");
        return;
    }
    const bool matches = captcha.compare(captcha_code, Qt::CaseInsensitive) == 0;
    if(!matches){
        refreshCaptcha();
        emit loginFailed("验证码错误");
        return;
    }
    int user_id = 0;
    if(!user_model.verifyLogin(user_name, password, user_id)){
        refreshCaptcha();
        emit loginFailed("登陆失败，请检查账号和密码");
        return;
    }
    emit loginSucceed(user_id);
    emit succeedLoginDetail(user_name);
}

