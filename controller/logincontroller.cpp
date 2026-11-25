#include "logincontroller.h"
#include <QRandomGenerator>
#include <QChar>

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

bool LoginController::checkStandard(const QString &message)
{
    for(auto ch : message.toUcs4()){
        const bool is_upper = ch >= 'A' && ch <= 'Z';
        const bool is_lower = ch >= 'a' && ch <= 'z';
        const bool is_digit = ch >= '0' && ch <= '9';
        if(!(is_upper || is_lower || is_digit)){
            return false;
        }
    }
    return true;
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
    bool wrong_password = false;
    bool ac_be_locked = false;
    if(!user_model.verifyLogin(user_name, password, user_id, wrong_password, ac_be_locked)){
        // qDebug() << "user_id =" << user_id << "wrong_password =" << wrong_password;
        refreshCaptcha();
        if(ac_be_locked){
            emit loginFailed("账号锁定中，请稍后再试");
            return;
        }
        if(wrong_password){
            const int attempts = ++failed_attempt[user_id];
            if(attempts >= 4 && user_model.lockErrorAccount(user_name)){
                // 清空记录
                failed_attempt.remove(user_id);
                emit loginFailed("错误输入过多，账号锁定 10 分钟");
                return;
            }
        }
        emit loginFailed("登陆失败，请检查账号和密码");
        return;
    }
    failed_attempt.remove(user_id);
    emit loginSucceed(user_id);
    emit succeedLoginDetail(user_name);
}

void LoginController::checkRegister(const QString &user_name, const QString &password, const QString confirm_password)
{
    if(user_name.toUcs4().size() < 6 || user_name.toUcs4().size() > 10 || password.toUcs4().size() < 6 || password.toUcs4().size() > 8){
        emit registerFailed("账号或密码长度不合理");
        return;
    }
    if(!checkStandard(user_name) || !checkStandard(password)){
        emit registerFailed("账号或密码只能包含英文字母和数字");
        return;
    }
    if(password != confirm_password){
        emit registerFailed("两次输入密码不一致");
        return;
    }
    QString error_message;
    if(!user_model.registerAccount(user_name, password, error_message)){
        emit registerFailed(error_message);
        return;
    }
    emit registerSucceed();
}


