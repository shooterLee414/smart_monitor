#ifndef NORMALVIDEOREVIEWWINDOW_H
#define NORMALVIDEOREVIEWWINDOW_H

#include <QWidget>
#include "floatingcapturebutton.h"
#include "imagedetailwidget.h"
#include <QTabBar>
#include <QStringList>
#include "topandunder.h"

class NormalVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit NormalVideoReviewWindow(QWidget *parent = nullptr);
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPlayerWidget();
    QWidget* initPreviewImageWidget();
    QTabBar* initDoubleButton();
    QWidget* initSelectImageListWidget();
    QWidget* createThumbnailCard(QWidget* parent, const QString& channel_name, const QString& capture_time, const QString& image_path);

private:
    FloatingCaptureButton* capture_button;
    ImageDetailWidget* image_detail;
    QTabBar* tabs;
    TopAndUnder top_and_under;

signals:
    void thumbnailCliecked(const QString& channel_name, const QString& capture_time, const QString& image_path);
    void detail_messgae();
    void requestReleventVideo(const QString& time_detail, const QString& source_detail);
};

#endif // NORMALVIDEOREVIEWWINDOW_H
