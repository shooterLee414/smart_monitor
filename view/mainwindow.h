#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QButtonGroup>
#include <QStackedWidget>
#include "monitormainwindow.h"
#include "normalvideoreviewwindow.h"
#include "controller/logincontroller.h"
#include "model/detectionworker.h"
#include <array>
#include <QSet>
#include <QCameraDevice>
#include <QStringList>
#include <QThread>
#include <QMetaObject>


class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void initLeftWidget();
    void setActiveNavigate(int page_id);
    void initRightWidget();
    std::array<QByteArray, 4> loadChannelBindings(QStringList& display_names, QString& fallback_video_path);
    std::array<QCameraDevice, 4> assignChannelDevices(const QList<QCameraDevice>& cameras, const std::array<QByteArray, 4>& bindings);

private:
    QWidget* left_widget = nullptr;
    QButtonGroup* navigate_group = nullptr;
    QStackedWidget* right_stack = nullptr;
    QPushButton* login_head;
    QLabel* login_name;
    QLabel* login_status;
    bool whether_login = false;
    QHBoxLayout* login_layout;
    QPushButton* out_button;
    QThread detection_thread;
    DetectionWorker* detection_worker = nullptr;


signals:
    void pageRequested(int page_id);
    void accountRequested();
};

#endif // MAINWINDOW_H
