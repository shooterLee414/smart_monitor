#ifndef IMAGEDETAILWIDGET_H
#define IMAGEDETAILWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QString>

class ImageDetailWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ImageDetailWidget(QWidget *parent = nullptr);
    void initUnderWidget();
    void initTopWidget();
    QWidget* initMessageListWidget();
    QWidget* initPreviewImageWidget();
    void setImageInfo(const QString& channel_name, const QString& capture_time, const QString& image_path);

private:
    QWidget* top_widget;
    QWidget* under_widget;
    QPushButton* back_button;
    QPushButton* view_video;
    QString about_source_detail;
    QString about_time_detail;
    QLabel* source_detail = nullptr;
    QLabel* time_detail = nullptr;
    QLabel* image_label = nullptr;


signals:
    void backRequested();
    void findReleventVideo(const QString& time_detail, const QString& source_detail);
};

#endif // IMAGEDETAILWIDGET_H
