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

class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(const QStringList& camera_names, QWidget *parent = nullptr);
    QWidget* initBottomQuadWidget(const QStringList& camera_names);
    QWidget* initBottomSingleWidget(const QStringList& camera_names);
    void initButtonWidget(QVBoxLayout *channel_layout);
    void initFloatingCaptureButton();
    QFrame* drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected);
    CameraPreview* addCameraPreview(QGridLayout* grid_layout, int row, int column);
    void showSingleFrame(const QImage& image);


private:
    QWidget* bottom_widget;
    QVBoxLayout* channel_layout;
    QStackedLayout* bottom_stack;
    CameraPreview* single_preview = nullptr;
    QCheckBox* motion_check_box;
    TopAndUnder top_and_under;
    QLabel* count = nullptr;

signals:
    void detectionRequested(bool enabled);
    void singleFrameCapture(const cv::Mat& frame);

public slots:
    void switch_to_channel1();
    void switch_to_channel4();
};

#endif // MONITORMAINWINDOW_H
