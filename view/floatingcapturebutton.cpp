#include "floatingcapturebutton.h"
#include <QApplication>

void FloatingCaptureButton::mousePressEvent(QMouseEvent *event)
{
    // 鼠标按下左键触发
    if(event->button() == Qt::LeftButton){
        // 按下瞬间记录鼠标开始值
        mouse_start = event->globalPosition().toPoint();
        button_start = pos();
        dragging = false;
    }
    QPushButton::mousePressEvent(event);
}

void FloatingCaptureButton::mouseMoveEvent(QMouseEvent *event)
{
    if(!(event->buttons() & Qt::LeftButton)){
        return;
    }
    // 计算偏移量
    const QPoint delta = event->globalPosition().toPoint() - mouse_start;
    if(!dragging && delta.manhattanLength() < QApplication::startDragDistance()){   // 通过计算曼哈顿距离跟系统默认的防抖距离
        return;
    }
    // 超过阈值，进行拖动
    dragging = true;
    // 视觉效果加入
    setDown(false);
    // 目标位置 = 初始位置 + 鼠标移动量
    const QPoint target = button_start + delta;
    // 计算按钮在父窗口允许移动的最大 X 和 Y 坐标
    // qMax: 做一个下限，min 必为 0
    const int max_x = qMax(0, parentWidget()->width() - width());
    const int max_y = qMax(0, parentWidget()->height() - height());
    move(qBound(0, target.x(), max_x), qBound(0, target.y(), max_y));
}

void FloatingCaptureButton::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton && dragging){
        dragging = false;
        event->accept();
        return;
    }
    QPushButton::mouseReleaseEvent(event);
}
