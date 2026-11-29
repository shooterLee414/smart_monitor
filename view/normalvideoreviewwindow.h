#ifndef NORMALVIDEOREVIEWWINDOW_H
#define NORMALVIDEOREVIEWWINDOW_H

#include <QWidget>
#include "floatingcapturebutton.h"
#include "imagedetailwidget.h"
#include <QTabBar>
#include <QStringList>
#include "topandunder.h"
#include <QMediaPlayer>
#include <QVariant>
#include <QListWidget>
#include <QComboBox>
#include "videoplayerwidget.h"
#include <QStackedLayout>
#include "movingdetectvideoreviewwindow.h"

class NormalVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit NormalVideoReviewWindow(QWidget *parent = nullptr);
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPreviewImageWidget();
    QTabBar* initDoubleButton();
    QWidget* initSelectImageListWidget();
    QWidget* initPlayerWidget();
    QWidget* createThumbnailCard(QWidget* parent, const QString& channel_name, const QString& capture_time, const QString& image_path);
    void playRelatedVideo(const QString& video_path, const QVariant& position);
    void showVideoList(const QVariantList& rows);
    void showChannels(const QVariantList& rows);

private:
    FloatingCaptureButton* capture_button;
    ImageDetailWidget* image_detail;
    QTabBar* tabs;
    TopAndUnder top_and_under;
    QListWidget* video_record_list = nullptr;
    QLabel* video_count_label = nullptr;
    QComboBox* video_channel_box = nullptr;
    VideoPlayerWidget* player_widget = nullptr;
    QStackedLayout* body_stack = nullptr;

signals:
    void thumbnailCliecked(const QString& channel_name, const QString& capture_time, const QString& image_path);
    void detail_messgae();
    void requestReleventVideo(const QString& time_detail, const QString& source_detail);
    void requestVideoList(const QDate& date, int channel_id, const QTime& start, const QTime& end);
};

#endif // NORMALVIDEOREVIEWWINDOW_H
