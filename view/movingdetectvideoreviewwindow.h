#ifndef MOVINGDETECTVIDEOREVIEWWINDOW_H
#define MOVINGDETECTVIDEOREVIEWWINDOW_H

#include <QWidget>
#include "topandunder.h"
#include "videoplayerwidget.h"
#include "floatingcapturebutton.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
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

class MovingDetectVideoReviewWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MovingDetectVideoReviewWindow(QWidget *parent = nullptr);
    void initFloatingCaptureButton();
    QWidget* initSelectVideoListWidget();
    QWidget* initPlayerWidget();
    void showVideoList(const QVariantList& rows);
    void showChannels(const QVariantList& rows);
    void playRelatedVideo(const QString& video_path, const QVariant& position);
private:
    TopAndUnder top_and_under;
    VideoPlayerWidget* player_widget = nullptr;
    QComboBox* video_channel_box = nullptr;
    QListWidget* video_record_list = nullptr;
    QLabel* video_count_label = nullptr;

signals:
    void requestVideoList(const QDate& date, int channel_id, const QTime& start, const QTime& end);
    void playbackSnapshotRequested(const QImage& image, const QString& video_path, qint64 position_ms);

public slots:
    void updateDiskStatus(double percent, bool is_low){
        top_and_under.updateDiskStatus(percent, is_low);
    };
};

#endif // MOVINGDETECTVIDEOREVIEWWINDOW_H
