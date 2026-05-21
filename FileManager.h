#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QObject>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QDebug>

class FileManager : public QObject
{
    Q_OBJECT
        Q_DISABLE_COPY(FileManager)

public:
    explicit FileManager(QObject* parent = nullptr);

public slots:
    bool saveToFile(const QString& filePath, const QString& jsonData);
    QString loadFromFile(const QString& filePath);
    bool fileExists(const QString& filePath);
};

#endif // FILEMANAGER_H