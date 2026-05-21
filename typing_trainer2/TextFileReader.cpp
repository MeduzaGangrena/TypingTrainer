#include "TextFileReader.h"
#include <QFile>
#include <QDebug>

TextFileReader::TextFileReader(QObject* parent) : QObject(parent)
{
}

QString TextFileReader::loadTextFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open file:" << filePath;
        return QString();
    }

    // Читаем весь файл в байтовый массив
    QByteArray data = file.readAll();
    file.close();

    // Преобразуем в строку UTF-8
    QString content = QString::fromUtf8(data);

    qDebug() << "File loaded:" << filePath;
    qDebug() << "File size:" << data.size() << "bytes";
    qDebug() << "Content preview:" << content.left(200);

    return content;
}