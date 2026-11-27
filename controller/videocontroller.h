#ifndef VIDEOCONTROLLER_H
#define VIDEOCONTROLLER_H

#include <QObject>
#include "view/imagedetailwidget.h"
#include "view/normalvideoreviewwindow.h"
#include "model/videomodel.h"

class videoController : public QObject
{
    Q_OBJECT
public:
    explicit videoController(QObject *parent = nullptr);
    void sendRequestSearchDatabase();

private:
    videoModel video_model;
    NormalVideoReviewWindow normal_video_review;
    ImageDetailWidget image_detail;

signals:
    void searchDatabase(const QString& time_detail, const QString& source_detail);
};

#endif // VIDEOCONTROLLER_H
