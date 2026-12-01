#include "recordingmodel.h"

RecordingModel::RecordingModel(QObject *parent)
    : QObject{parent}
{}

QString RecordingModel::createOutputPath(int channel_number) const
{
    if(channel_number < 1 || channel_number > 4){
        return{};
    }
    const QString movies_dir = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation);
    if(movies_dir.isEmpty()){
        return{};
    }
    const QString output_dir = QDir(movies_dir).filePath("smart_monitor/movies");
    if(!QDir().mkpath(output_dir)){
        return{};
    }
    // 建立格式
    const QString time_stamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz");
    const QString unique_id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QString file_name = QStringLiteral("CH_0%1_%2_%3.mp4").arg(channel_number).arg(time_stamp).arg(unique_id);
    return QDir(output_dir).filePath(file_name);
}


