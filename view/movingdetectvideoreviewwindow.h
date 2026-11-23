#ifndef MOVINGDETECTVIDEOREVIEWWINDOW_H
#define MOVINGDETECTVIDEOREVIEWWINDOW_H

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
#include <QTabBar>

class MovingDetectVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MovingDetectVideoReviewWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initUnderWidget();
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPlayerWidget();
private:
    QWidget* top_widget;
    QWidget* under_widget;

signals:

};

#endif // MOVINGDETECTVIDEOREVIEWWINDOW_H
