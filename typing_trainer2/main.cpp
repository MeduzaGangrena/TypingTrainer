#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "FileManager.h"
#include "TextFileReader.h"

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    // Создаем объекты для работы с файлами
    FileManager fileManager;
    TextFileReader textFileReader;

    QQmlApplicationEngine engine;

    // Регистрируем как контекстные свойства
    engine.rootContext()->setContextProperty("fileManager", &fileManager);
    engine.rootContext()->setContextProperty("textFileReader", &textFileReader);

    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/typing_trainer2/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}