#ifndef VIDEOPLAYERWIDGET_H
#define VIDEOPLAYERWIDGET_H

#include <QFrame>
#include <QMediaPlayer>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QVideoWidget>
#include <QVariant>
#include <QUrl>
#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QDebug>
#include <QImage>

class VideoPlayerWidget : public QFrame
{
    Q_OBJECT

public:
    explicit VideoPlayerWidget(QWidget* parent = nullptr);
    void playWhenSeekable();
    void playFile(const QString& video_path, const QVariant& position);
    void setSource(const QString& video_path);
    void stopPlayBack();
    void captureSnapshot();

signals:
    void snapshotReady(const QImage& image, const QString& video_path, qint64 position_ms);

protected:
    void hideEvent(QHideEvent* event) override;

private:
    QMediaPlayer* player = nullptr;
    QVideoSink* video_sink = nullptr;
    QString recording_path;
    qint64 pending_position_ms = -1;
    QLabel* play_back_status = nullptr; // 用于放出不存在的视频来源
};

#endif // VIDEOPLAYERWIDGET_H
