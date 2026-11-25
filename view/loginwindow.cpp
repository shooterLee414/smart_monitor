#include "loginwindow.h"
#include <QImage>
#include <QPixmap>
#include <QSizePolicy>
#include <QStackedLayout>
#include <QVideoFrame>
#include <QVideoSink>
#include "controller/logincontroller.h"
#include <QMessageBox>
#include <QTimer>
#include <QIcon>
#include <QGridLayout>


LoginWindow::LoginWindow(QWidget *parent)
    : QWidget{parent}, user_model{db_conn}, login_control{user_model}
{
    initLoginWindow();
    connect(this, &LoginWindow::loginRequested, &login_control, &LoginController::checkAccount);
    connect(this, &LoginWindow::registerRequested, &login_control, &LoginController::checkRegister);
    connect(&login_control, &LoginController::loginSucceed, this, [this]{
        auto* box = new QMessageBox(QMessageBox::Information, "提示", "登陆成功！", QMessageBox::Ok, this);
        box->setAttribute(Qt::WA_DeleteOnClose);
        connect(box, &QMessageBox::finished, this, &LoginWindow::backRequested);
        box->open();
        QTimer::singleShot(100000, box, &QMessageBox::accept);
    });
    connect(&login_control, &LoginController::succeedLoginDetail, this, &LoginWindow::loginSucceed);
    connect(&login_control, &LoginController::loginFailed, this, [this](const QString& message){
        QMessageBox::warning(this, "登陆失败", message);
    });
    connect(&login_control, &LoginController::registerFailed, this, [this](const QString& message){
        QMessageBox::warning(this, "注册失败", message);
    });
}

void LoginWindow::initLoginWindow()
{
    auto* stack_layout = new QStackedLayout(this);
    stack_layout->setContentsMargins(0, 0, 0, 0);
    stack_layout->setStackingMode(QStackedLayout::StackAll);
    // 视频占满
    auto* video_label = new QLabel(this);
    video_label->setAlignment(Qt::AlignCenter);
    video_label->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    stack_layout->addWidget(video_label);
    // 上层：左半边留空，右半边放登录面板
    auto* foreground = new QWidget(this);
    auto* main_layout = new QHBoxLayout(foreground);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);
    auto* login_panel = new QFrame(foreground);
    login_panel->setObjectName("loginPanel");
    login_panel->setStyleSheet(
        "QFrame#loginPanel { background-color: #111720; }"
        "QFrame#loginCard { background-color: #19222D; "
        "border: 1px solid #2D3B4B; border-radius: 8px; }"
        );

    main_layout->addStretch(1);
    main_layout->addWidget(login_panel, 1);
    stack_layout->addWidget(foreground);
    stack_layout->setCurrentWidget(foreground);

    // 右半边：把原来的登录卡片居中
    auto* panel_layout = new QVBoxLayout(login_panel);
    auto* login_widget = new QFrame(login_panel);
    login_widget->setObjectName("loginCard");
    login_widget->setFixedWidth(360);
    panel_layout->addWidget(login_widget, 0, Qt::AlignCenter);

    auto* card_layout = new QVBoxLayout(login_widget);
    card_layout->setContentsMargins(24, 24, 24, 24);

    card_layout->setSpacing(16);
    // 标题
    auto* login_title = new QLabel("智能物流管理系统登录页面");
    login_title->setAlignment(Qt::AlignCenter); // 标题居中
    QFont font = login_title->font();
    font.setPointSize(14);
    font.setBold(true);
    login_title->setFont(font);
    card_layout->addWidget(login_title);
    // 输入表单
    auto* form_layout = new QGridLayout;
    form_layout->setSpacing(12);
    // 账号
    auto* account_input = new QLineEdit;
    account_input->setPlaceholderText("请输入账号");
    form_layout->addWidget(new QLabel("账号"), 0, 0);
    form_layout->addWidget(account_input, 0, 1);
    // 密码
    auto* password_edit = new QLineEdit;
    password_edit->setEchoMode(QLineEdit::Password);
    password_edit->setPlaceholderText("请输入密码");
    // 小眼睛加载框里
    auto* eye_action = password_edit->addAction(QIcon(":/eye_close.png"), QLineEdit::TrailingPosition);
    connect(eye_action, &QAction::triggered, this, [password_edit, eye_action]{
        bool is_password = (password_edit->echoMode() == QLineEdit::Password);
        // 切换
        password_edit->setEchoMode(is_password ? QLineEdit::Normal : QLineEdit::Password);
        eye_action->setIcon(QIcon(is_password ? ":/eye.png" : ":/eye_close.png"));
    });
    form_layout->addWidget(new QLabel("密码"), 1, 0);
    form_layout->addWidget(password_edit, 1, 1);
    // 验证码（验证码输入框 + 图片/文字）
    auto* captcha_layout = new QHBoxLayout;
    auto* captcha_edit = new QLineEdit;
    captcha_edit->setPlaceholderText("4位验证码");
    auto* captcha_check = new QPushButton(login_control.currentCaptcha());
    captcha_check->setStyleSheet("background: #e0e0e0; font-weight: bold; padding: 4px;");
    captcha_check->setFixedWidth(80);
    connect(captcha_check, &QPushButton::clicked, this, [this, captcha_check, captcha_edit]{
        login_control.refreshCaptcha();
        captcha_check->setText(login_control.currentCaptcha());
        captcha_edit->clear();
    });
    connect(&login_control, &LoginController::captchaChanged, this, [captcha_check, captcha_edit](const QString& code){
        captcha_check->setText(code);
        captcha_edit->clear();
    });

    captcha_layout->addWidget(captcha_edit);
    captcha_layout->addWidget(captcha_check);
    auto* captcha = new QLabel("验证码");
    form_layout->addWidget(captcha, 2, 0);
    form_layout->addWidget(captcha_edit, 2, 1);
    form_layout->addWidget(captcha_check, 2, 2);
    form_layout->setColumnStretch(1, 1);
    // 将表单添加到卡片布局中
    card_layout->addLayout(form_layout);

    // 5. 按钮栏（登录 & 退出）
    auto* button_layout = new QHBoxLayout;
    auto* login_button = new QPushButton("登录");
    auto* back_button = new QPushButton("返回");
    // 登陆逻辑
    connect(login_button, &QPushButton::clicked, this, [this, account_input, password_edit, captcha_edit]{
        if(register_mode){
            emit registerRequested(account_input->text(), password_edit->text(), captcha_edit->text());
            return;
        }
        emit loginRequested(account_input->text().trimmed(), password_edit->text(), captcha_edit->text().trimmed());
    });
    // 点击退出，返回主界面
    connect(back_button, &QPushButton::clicked, this, &LoginWindow::backRequested);

    login_button->setObjectName("primaryButton");
    login_button->ensurePolished();
    back_button->ensurePolished();

    login_button->setFixedSize(120, 44);
    back_button->setFixedSize(120, 44);
    button_layout->setSpacing(12);

    button_layout->addWidget(login_button);
    button_layout->addWidget(back_button);
    card_layout->addLayout(button_layout);

    auto* register_link = new QPushButton("没有账号？立即注册", login_widget);
    register_link->setFlat(true);
    register_link->setCursor(Qt::PointingHandCursor);
    register_link->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            border: none;
            padding: 0;
            font-size: 12px;
            color: #9BD6FA;
            text-decoration: underline;
        }

        QPushButton:hover, QPushButton:focus {
            color: #E3EDF6;
        }
    )");
    card_layout->addWidget(register_link, 0, Qt::AlignCenter);
    // 设置两款不同的样式
    auto setRegisterMode = [this, login_title, login_button, register_link, captcha, captcha_edit, captcha_check](bool enabled) {
        register_mode = enabled;
        login_button->setText(enabled ? "注册" : "登录");
        login_title->setText(enabled ? "智能物流管理系统注册页面" : "智能物流管理系统登录页面");
        register_link->setText(enabled ? "已有账户？立即登录" : "没有账号？立即注册");
        captcha->setText(enabled ? "确认密码" : "验证码");
        captcha_edit->clear();
        captcha_edit->setPlaceholderText(enabled ? "请再次输入密码" : "4位验证码");
        captcha_edit->setEchoMode(enabled ? QLineEdit::Password : QLineEdit::Normal);
        captcha_check->setVisible(!enabled);
    };
    connect(register_link, &QPushButton::clicked, this, [this, setRegisterMode] {
        setRegisterMode(!register_mode);
    });
    connect(&login_control, &LoginController::registerSucceed, this, [this, setRegisterMode, password_edit]{
        auto* box = new QMessageBox(QMessageBox::Information, "提示", "注册成功！请登录", QMessageBox::Ok, this);
        box->setAttribute(Qt::WA_DeleteOnClose);
        connect(box, &QMessageBox::finished, this, [this, setRegisterMode, password_edit]{
            password_edit->clear();
            setRegisterMode(false);
            login_control.refreshCaptcha();
        });
        box->open();
        QTimer::singleShot(100000, box, &QMessageBox::accept);
    });

    auto* player = new QMediaPlayer(this);
    auto* video_sink = new QVideoSink(this);
    player->setVideoSink(video_sink);

    connect(video_sink, &QVideoSink::videoFrameChanged, this,[video_label](const QVideoFrame &frame) {
        const QImage image = frame.toImage();
        if (image.isNull() || video_label->size().isEmpty()) {
            return;
        }
        video_label->setPixmap(QPixmap::fromImage(image).scaled(video_label->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    });


    player->setSource(QUrl("qrc:/video/login-cat.mp4"));
    player->setLoops(QMediaPlayer::Infinite);
    player->play();
}
