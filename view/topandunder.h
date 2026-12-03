#ifndef TOPANDUNDER_H
#define TOPANDUNDER_H

#include <QWidget>
#include <QLabel>
#include <QString>
#include <qstringliteral.h>

class TopAndUnder : public QWidget
{
    Q_OBJECT
public:
    explicit TopAndUnder(QWidget *parent = nullptr);
    QWidget* initTopWidget(const QString& title);
    QWidget* initUnderWidget();
    QLabel* io_label = nullptr;

signals:

public slots:
    void updateDiskStatus(double percent, bool is_low);

};

#endif // TOPANDUNDER_H
