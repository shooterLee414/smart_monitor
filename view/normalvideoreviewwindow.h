#ifndef NORMALVIDEOREVIEWWINDOW_H
#define NORMALVIDEOREVIEWWINDOW_H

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

class NormalVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit NormalVideoReviewWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initUnderWidget();
    void initFloatingCaptureButton();
    QWidget* initSelectListWidget();
    QWidget* initPlayerWidget();
    QWidget* initPreviewImageWIdget();
    QTabBar* initDoubleButton();
private:
    QWidget* top_widget;
    QWidget* under_widget;
signals:
};

#endif // NORMALVIDEOREVIEWWINDOW_H
