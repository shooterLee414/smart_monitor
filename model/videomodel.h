#ifndef VIDEOMODEL_H
#define VIDEOMODEL_H

#include <QObject>
#include "dbconn.h"

class videoModel : public QObject
{
    Q_OBJECT
public:
    explicit videoModel(QObject *parent = nullptr);
    // 函数确认数据库是否正确
    void checkDatabase(const QString& time_detail, const QString& source_detail);
private:
    DbConn db;

signals:
    // 用信号接收数据库信息
    void checkOutDatabase(const QString& time_detail, const QString& source_detail);
    // 信号送出位置和路径
    void sendPathAndPos(const QString& video_path, const QVariant postion);

};

#endif // VIDEOMODEL_H
