#ifndef IMAGEDETAILWIDGET_H
#define IMAGEDETAILWIDGET_H

#include <QWidget>

class ImageDetailWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ImageDetailWidget(QWidget *parent = nullptr);
    void initUnderWidget();
    void initTopWidget();
    QWidget* initMessageListWidget();
    QWidget* initPreviewImageWidget();

private:
    QWidget* top_widget;
    QWidget* under_widget;

signals:
};

#endif // IMAGEDETAILWIDGET_H
