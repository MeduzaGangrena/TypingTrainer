#ifndef TEXTFILEREADER_H
#define TEXTFILEREADER_H

#include <QObject>
#include <QFile>
#include <QDebug>

class TextFileReader : public QObject
{
    Q_OBJECT
        Q_DISABLE_COPY(TextFileReader)

public:
    explicit TextFileReader(QObject* parent = nullptr);

public slots:
    QString loadTextFile(const QString& filePath);
};

#endif // TEXTFILEREADER_H