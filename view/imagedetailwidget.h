#ifndef IMAGEDETAILWIDGET_H
#define IMAGEDETAILWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QString>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QVBoxLayout>
#include <QDateTime>
#include <QTimer>
#include <QLocale>
#include <QFrame>
#include <QPushButton>
#include <QApplication>
#include <QStorageInfo>
#include <QPixmap>
#include <QScrollArea>

class ImageDetailWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ImageDetailWidget(QWidget *parent = nullptr);
    QWidget* initMessageListWidget();
    QWidget* initPreviewImageWidget();
    void setImageInfo(int picture_id, const QString& channel_name, const QString& capture_time, const QString& image_path, int video_type, const QVariant& video_position);
    void setZoomPercent(int percent);
    void setPictureNavigationEnabled(bool can_go_previous, bool can_go_next);

private:
    QPushButton* back_button;
    QPushButton* view_video;
    QString about_source_detail;
    QString about_time_detail;
    QLabel* source_detail = nullptr;
    QLabel* time_detail = nullptr;
    QLabel* image_label = nullptr;
    QPixmap original_pixmap;
    int zoom_percent = 100;
    QLabel* zoom_label = nullptr;
    int current_picture_id = 0;
    QPushButton* previous_picture_button = nullptr;
    QPushButton* next_picture_button = nullptr;
    QLabel* picture_type_label = nullptr;
    QScrollArea* scroll = nullptr;
    QLabel* video_position_detail = nullptr;

signals:
    void backRequested();
    void findReleventVideo(int current_picture_id);
    void pictureStepRequested(int step);
};

#endif // IMAGEDETAILWIDGET_H
