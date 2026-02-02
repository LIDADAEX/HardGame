#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "./src/core/logger.h"

void initial();

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("HardGame", "Main");

    initial();

    return app.exec();
}

void initial()
{
    auto& logger = Logger::instance();
    logger.initialize();
    logger.installQtMessageHandler();

    LOG_INFO("初始化完成");
}
