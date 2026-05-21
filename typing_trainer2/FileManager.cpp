#include "FileManager.h"

FileManager::FileManager(QObject* parent) : QObject(parent)
{
}

bool FileManager::saveToFile(const QString& filePath, const QString& jsonData)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for writing:" << filePath;
        return false;
    }

    QTextStream out(&file);
    out << jsonData;
    file.close();

    qDebug() << "File saved successfully:" << filePath;
    return true;
}

QString FileManager::loadFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for reading:" << filePath;
        return QString();
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    qDebug() << "File loaded successfully:" << filePath;
    return content;
}

bool FileManager::fileExists(const QString& filePath)
{
    return QFile::exists(filePath);
}