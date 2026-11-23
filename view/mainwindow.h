#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QButtonGroup>

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void initLeftWidget();
    void setActiveNavigate(int page_id);

private:
    QWidget* left_widget = nullptr;
    QButtonGroup* navigate_group = nullptr;

signals:
    void pageRequested(int page_id);
};

#endif // MAINWINDOW_H
