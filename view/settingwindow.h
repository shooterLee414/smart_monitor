#ifndef SETTINGWINDOW_H
#define SETTINGWINDOW_H

#include <QWidget>
#include <QString>
#include "topandunder.h"

class SettingWindow : public QWidget
{
    Q_OBJECT
public:
    explicit SettingWindow(QWidget *parent = nullptr);
    QWidget* initStorageWidget();
    QWidget* CreateDirectoryRow(const QString& title, const QString& example_path);
    QWidget* initChannelWidget();
    QWidget* createChannelRow(const QString& channel_id, const QString& display_name, const QString& device_name);
    QWidget* initButtonWidget();

private:
    TopAndUnder top_and_under;

signals:
};

#endif // SETTINGWINDOW_H
