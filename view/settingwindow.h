#ifndef SETTINGWINDOW_H
#define SETTINGWINDOW_H

#include <QWidget>
#include <QString>
#include "topandunder.h"
#include <QCameraDevice>
#include <QList>
#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDebug>
#include <array>
#include <QDir>
#include <QSaveFile>
#include <QStandardPaths>
#include <QIODevice>
#include <QByteArray>
#include <QFileDialog>

class SettingWindow : public QWidget
{
    Q_OBJECT
public:
    static constexpr int default_detection_interval_ms = 500;
    static constexpr int min_detection_interval_ms = 1;
    static constexpr int max_detection_interval_ms = 3600000;

    explicit SettingWindow(const QList<QCameraDevice>& cameras, QWidget *parent = nullptr);
    QWidget* initStorageWidget();
    QWidget* CreateDirectoryRow(const QString& title, const QString& example_path, QLineEdit*& out_edit);
    QWidget* initChannelWidget(const QList<QCameraDevice>& cameras);
    QWidget* createChannelRow(int channel_index, const QString& channel_id, const QString& display_name, const QList<QCameraDevice>& camera);
    QWidget* initButtonWidget();
    void restoreChannelBindings(const std::array<QByteArray, 4>& bindings, const QStringList& display_names);
    std::array<QLineEdit*, 4> channel_name_edits{};
    void setFallbackVideoPath(const QString& path);
    void setVideoSaveDirectory(const QString& directory);
    void setPictureSaveDirectory(const QString& directory);
    void restoreStorageSettings(const QString& video_dir, const QString& picture_dir, int detection_interval_ms);

private:
    TopAndUnder top_and_under;
    std::array<QComboBox*, 4> channel_boxs{};
    bool saveChannelConfig(const QJsonObject& channels);
    QLineEdit* fallback_video_edit = nullptr;
    QLineEdit* video_dir_path = nullptr;
    QLineEdit* picture_dir_path = nullptr;
    QDoubleSpinBox* interval_spin = nullptr;

signals:
    void refreshMonitorWindow(bool refresh);
    void channelConfigSaved();

public slots:
    void updateDiskStatus(double percent, bool is_low){
        top_and_under.updateDiskStatus(percent, is_low);
    };
};

#endif // SETTINGWINDOW_H
