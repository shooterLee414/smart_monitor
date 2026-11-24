#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QStackedLayout>
#include "camerapreview.h"



class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(QWidget *parent = nullptr);
    void initTopWidget();
    QWidget* initBottomQuadWidget();
    QWidget* initBottomSingleWidget();
    void initUnderWidget();
    void initButtonWidget(QVBoxLayout *channel_layout, int channel_id);
    void initFloatingCaptureButton();
    QFrame* drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected);
    CameraPreview* addCameraPreview(QGridLayout* grid_layout, int row, int column);
    void showSingleFrame(const QImage& image);


private:
    QWidget* top_widget;
    QWidget* bottom_widget;
    QWidget* under_widget;
    QVBoxLayout* channel_layout;
    QStackedLayout* bottom_stack;
    CameraPreview* single_preview = nullptr;  // 新增这一行

signals:
    void detectionRequested(bool enabled);
    void singleFrameCapture(const cv::Mat& frame);

public slots:
    void switch_to_channel1();
    void switch_to_channel4();
};

#endif // MONITORMAINWINDOW_H
