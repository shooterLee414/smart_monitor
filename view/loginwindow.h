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

class LoginWindow : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget *parent = nullptr);
    void initLoginWindow();
    void checkAccount();


signals:
    void backRequested();
};

#endif // LOGINWINDOW_H
