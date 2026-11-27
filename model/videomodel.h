#ifndef VIDEOMODEL_H
#define VIDEOMODEL_H

#include <QObject>

class videoModel : public QObject
{
    Q_OBJECT
public:
    explicit videoModel(QObject *parent = nullptr);
    void checkDatabase();

signals:
    void sendPathAndPos(const QString& video_path, const int postion);

};

#endif // VIDEOMODEL_H
