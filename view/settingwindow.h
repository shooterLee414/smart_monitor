#ifndef SETTINGWINDOW_H
#define SETTINGWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QRadioButton>
#include <QStackedLayout>
#include <QComboBox>
#include "camerapreview.h"

class SettingWindow : public QWidget
{
    Q_OBJECT
public:
    explicit SettingWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initUnderWidget();
    QWidget* initStorageWidget();
    QWidget* CreateDirectoryRow(const QString& title, const QString& example_path);
    QWidget* initChannelWidget();
    QWidget* createChannelRow(const QString& channel_id, const QString& display_name, const QString& device_name);
    QWidget* initButtonWidget();

private:
    QWidget* top_widget;
    QWidget* under_widget;

signals:
};

#endif // SETTINGWINDOW_H
