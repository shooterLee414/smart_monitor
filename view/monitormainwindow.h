#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QStackedLayout>
#include "camerapreview.h"
#include <QCheckBox>
#include "topandunder.h"
#include <QStringList>
#include <QCameraDevice>
#include <array>
#include <QEvent>
#include <QMouseEvent>
#include <QFileInfo>
#include "controller/recordingcontroller.h"
#include "controller/cameracontroller.h"
#include "model/detectionworker.h"

class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(const std::array<QCameraDevice, 4>& channel_devices, RecordingController* recording_control, QWidget *parent = nullptr, DetectionWorker* worker = nullptr);
    QWidget* initBottomQuadWidget(const std::array<QCameraDevice, 4>& channel_devicess, RecordingController* recording_control);
    QWidget* initBottomSingleWidget(const std::array<QCameraDevice, 4>& channel_devices);
    void initButtonWidget(QVBoxLayout *channel_layout);
    void initFloatingCaptureButton();
    QFrame* drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected, QLabel*& name_label);
    CameraPreview* addCameraPreview(QGridLayout* grid_layout, int row, int column);
    void showSingleFrame(const QImage& image);
    void applyChannelDevices(const std::array<QCameraDevice, 4>& devices);
    void setDetectionInterval(int milliseconds);
    void setChannelDisplayNames(const QStringList& display_names);
    void selectChannel(int index);
    void setFallbackVideoPath(const QString& path);
    void updateQuadOnlineCount();


private:
    QWidget* bottom_widget;
    QVBoxLayout* channel_layout;
    QStackedLayout* bottom_stack;
    CameraPreview* single_preview = nullptr;
    QCheckBox* motion_check_box;
    TopAndUnder top_and_under;
    QLabel* count = nullptr;
    std::array<CameraPreview*, 4> channel_previews{};
    std::array<CameraController*, 4> quad_controllers{};
    std::array<QCameraDevice, 4> current_devices{};
    std::array<QLabel*, 4> quad_name_labels{};
    QLabel* single_name_label = nullptr;
    int select_channel = 0;
    QLabel* single_channel_label = nullptr;
    std::array<bool, 4> channel_online{};
    DetectionWorker* detection_worker = nullptr;


protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

signals:
    void detectionRequested(bool enabled);
    void singleFrameCapture(const cv::Mat& frame, int channel_number);
    void quadFrameCapture(const std::array<cv::Mat, 4> frame);
    void selectedCameraAboutToChange();
    void snapshotRequested(const QImage& image, int channel_number);

public slots:
    void switch_to_channel1();
    void switch_to_channel4();
    void updateDiskStatus(double percent, bool is_low);

};

#endif // MONITORMAINWINDOW_H
