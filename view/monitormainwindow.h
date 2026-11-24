#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QStackedLayout>
#include <QList>
#include <array>
#include "camerapreview.h"

class QCheckBox;



class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(QWidget *parent = nullptr);
    void initTopWidget();
    QWidget* initBottomQuadWidget();
    QWidget* initBottomSingleWidget();
    void initUnderWidget();
    void initButtonWidget(QVBoxLayout *channel_layout);
    void initFloatingCaptureButton();
    QFrame* drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected);
    CameraPreview* addCameraPreview(QGridLayout* grid_layout, int row, int column);
    void showChannelFrame(int channel_index, const QImage& image);
    void setDetectionChecked(bool enabled);


private:
    QWidget* top_widget;
    QWidget* bottom_widget;
    QWidget* under_widget;
    QVBoxLayout* channel_layout;
    QStackedLayout* bottom_stack;
    CameraPreview* single_preview = nullptr;
    std::array<CameraPreview*, 4> quad_previews{};
    QList<QCheckBox*> detection_switches;

signals:
    void detectionRequested(bool enabled);
    void channelFrameCaptured(int channel_index, const cv::Mat& frame);
    void monitorLayoutChanged();

public slots:
    void switch_to_channel1();
    void switch_to_channel4();
};

#endif // MONITORMAINWINDOW_H
