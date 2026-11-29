#ifndef MOVINGDETECTVIDEOREVIEWWINDOW_H
#define MOVINGDETECTVIDEOREVIEWWINDOW_H

#include <QWidget>
#include "topandunder.h"
#include "videoplayerwidget.h"

class MovingDetectVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MovingDetectVideoReviewWindow(QWidget *parent = nullptr);
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPlayerWidget();
private:
    TopAndUnder top_and_under;
    VideoPlayerWidget* player_widget = nullptr;

signals:

};

#endif // MOVINGDETECTVIDEOREVIEWWINDOW_H
