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

class VideoPlayerWidget : public QFrame
{
public:
    explicit VideoPlayerWidget(QWidget* parent = nullptr);
    void playWhenSeekable();
    void playFile(const QString& video_path, const QVariant& position);
    void setSource(const QUrl& source);
    void stopPlayBack();

protected:
    void hideEvent(QHideEvent* event) override;

private:
    QMediaPlayer* player = nullptr;
    qint64 pending_position_ms = -1;
    QLabel* play_back_status = nullptr; // 用于放出不存在的视频来源
};

#endif // VIDEOPLAYERWIDGET_H
