#ifndef MONITORMAINWINDOW_H
#define MONITORMAINWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QRadioButton>
#include <QStackedLayout>
#include "camerapreview.h"
#include "floatingcapturebutton.h"


class MonitorMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorMainWindow(QWidget *parent = nullptr);
    void initTopWidget();
    QWidget* initBottomQuadWidget();
    QWidget* initBottomSingleWidget();
    void initUnderWidget();
    void initButtonWidget(QVBoxLayout* channel_layout);
    void initFloatingCaptureButton();
    QFrame* drawChannelRow(QWidget* channel_panel, const QString& name,const QString& channel_number, bool online, bool selected);
    CameraPreview* addCameraPreview(QGridLayout* grid_layout, int row, int column);


private:
    QWidget* top_widget;
    QWidget* bottom_widget;
    QWidget* under_widget;
    QVBoxLayout* channel_layout;
    QStackedLayout* bottom_stack;

signals:

public slots:
    void switch_to_channel1();
    void switch_to_channel4();
};

#endif // MONITORMAINWINDOW_H
