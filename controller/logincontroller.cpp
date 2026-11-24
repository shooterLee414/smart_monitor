#include "logincontroller.h"

LoginController::LoginController(UserModel& model, QObject *parent)
    : QObject{parent}, user_model{model}
{}

void LoginController::checkAccount(const QString &user_name, const QString &password)
{
    if(user_name.isEmpty() || password.isEmpty()){
        emit loginFailed("请输入账号和密码");
        return;
    }
    int user_id = 0;
    if(!user_model.verifyLogin(user_name, password, user_id)){
        emit loginFailed("登陆失败，请检查账号和密码");
        return;
    }
    emit loginSucceed(user_id);
}

