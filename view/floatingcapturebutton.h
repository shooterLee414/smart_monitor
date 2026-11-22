#ifndef FLOATINGCAPTUREBUTTON_H
#define FLOATINGCAPTUREBUTTON_H

#include <QWidget>
#include <QMouseEvent>
#include <QPushButton>
#include <QPoint>

// 文档：https://doc.qt.io/qt-6.11/qmouseevent.html
class FloatingCaptureButton : public QPushButton
{
    Q_OBJECT
public:
    using QPushButton::QPushButton;
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
private:
    QPoint mouse_start;
    QPoint button_start;
    bool dragging = false;
signals:
};

#endif // FLOATINGCAPTUREBUTTON_H
