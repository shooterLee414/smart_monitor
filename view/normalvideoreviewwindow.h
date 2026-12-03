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
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QStackedLayout>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QLabel>
#include <QDateEdit>
#include <QComboBox>
#include <QTimeEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QSlider>
#include <QDebug>
#include <QPixmap>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QFileInfo>
#include <QUrl>
#include <QDate>
#include <QTime>
#include "videoplayerwidget.h"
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
    void playRelatedVideo(const QString& video_path, const QVariant& position);
    void showVideoList(const QVariantList& rows);
    void showChannels(const QVariantList& rows);
    void showPictures(const QVariantList& rows);
    void openEventPictures(int event_id);
    void renderPicturePage();
    void showPictureAt(int index);

private:
    QWidget* createThumbnailCard(QWidget* parent, int picture_index);

    FloatingCaptureButton* capture_button;
    ImageDetailWidget* image_detail;
    QTabBar* tabs;
    TopAndUnder top_and_under;
    QListWidget* video_record_list = nullptr;
    QListWidget* picture_record_list = nullptr;
    QLabel* video_count_label = nullptr;
    QLabel* picture_count_label = nullptr;
    QComboBox* video_channel_box = nullptr;
    VideoPlayerWidget* player_widget = nullptr;
    QStackedLayout* body_stack = nullptr;
    QGridLayout* thumbnail_grid = nullptr;
    QComboBox* picture_channel_box = nullptr;
    static constexpr int picture_grid_size = 3;
    static constexpr int pictures_per_page = picture_grid_size * picture_grid_size;
    QVariantList picture_rows;
    int current_picture_page = 0;
    QPushButton* previous_picture_page_button = nullptr;
    QPushButton* next_picture_page_button = nullptr;
    QLabel* picture_page_label = nullptr;
    int current_picture_index = -1;


signals:
    void thumbnailCliecked(int picture_id, const QString& channel_name, const QString& capture_time, const QString& image_path, int video_type, const QVariant& video_position);
    void detail_messgae();
    void requestReleventVideo(int picture_id);
    void requestVideoList(const QDate& date, int channel_id, const QTime& start, const QTime& end);
    void requestPictureList(const QDate& date, int channel_id, const QTime& start, const QTime& end);
    void playbackSnapshotRequested(const QImage& image, const QString& video_path, qint64 position_ms);

public slots:
    void updateDiskStatus(double percent, bool is_low){
        top_and_under.updateDiskStatus(percent, is_low);
    }
};

#endif // NORMALVIDEOREVIEWWINDOW_H
