#ifndef TOPANDUNDER_H
#define TOPANDUNDER_H

#include <QWidget>
#include <QLabel>
#include <QString>

class TopAndUnder : public QWidget
{
    Q_OBJECT
public:
    explicit TopAndUnder(QWidget *parent = nullptr);
    QWidget* initTopWidget(const QString& title);
    QWidget* initUnderWidget();

signals:
};

#endif // TOPANDUNDER_H
