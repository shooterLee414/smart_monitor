#ifndef NORMALVIDEOREVIEWWINDOW_H
#define NORMALVIDEOREVIEWWINDOW_H

#include <QWidget>
#include "floatingcapturebutton.h"
#include "imagedetailwidget.h"
#include <QTabBar>
#include <QStringList>

class NormalVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit NormalVideoReviewWindow(QWidget *parent = nullptr);
    void initTopWidget();
    void initUnderWidget();
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPlayerWidget();
    QWidget* initPreviewImageWidget();
    QTabBar* initDoubleButton();
    QWidget* initSelectImageListWidget();
    QWidget* createThumbnailCard(QWidget* parent, const QString& channel_name, const QString& capture_time, const QString& image_path);

private:
    QWidget* top_widget;
    QWidget* under_widget;
    FloatingCaptureButton* capture_button;
    ImageDetailWidget* image_detail;
    QTabBar* tabs;

signals:
    void thumbnailCliecked(const QString& channel_name, const QString& capture_time, const QString& image_path);
    void detail_messgae();
};

#endif // NORMALVIDEOREVIEWWINDOW_H
