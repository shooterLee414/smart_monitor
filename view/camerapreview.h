#ifndef CAMERAPREVIEW_H
#define CAMERAPREVIEW_H

#include <QWidget>
#include <QImage>
#include <QLabel>
#include <opencv2/core/mat.hpp>

class CameraWorker;

/**
 * @brief CameraPreview (View层)
 * 职责：纯粹的视频画面预览控件。
 * 负责自适应 16:9 比例居中渲染画面、展示提示信息。
 * 当需要采集硬件画面时，内部委托给 CameraWorker 执行。
 */
class CameraPreview : public QWidget
{
    Q_OBJECT
public:
    explicit CameraPreview(QWidget *parent = nullptr);
    void startCamera(int camera_id);
    void showFrame(const QImage& image);
    void showStatus(const QString& message);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updatePreview();

    QLabel* preview_label = nullptr;
    QImage latest_frame;
    CameraWorker* worker = nullptr; // 负责底层硬件采集的工作者 (Model)

signals:
    void rawFrameCapture(const cv::Mat& frame);
    void statusChanged(const QString& message);
};

#endif // CAMERAPREVIEW_H
