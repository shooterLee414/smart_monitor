#ifndef MOVINGDETECTVIDEOREVIEWWINDOW_H
#define MOVINGDETECTVIDEOREVIEWWINDOW_H

#include <QWidget>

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
