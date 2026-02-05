#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "src/core/logger.h"
#include "src/util/config/manager.h"

void initial(QQmlApplicationEngine& engine);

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
    initial(engine);

    engine.loadFromModule("HardGame", "Main");

    return app.exec();
}

void initial(QQmlApplicationEngine& engine)
{
    auto& logger = Logger::instance();
    logger.initialize();
    logger.installQtMessageHandler();

    Config::Manager& manager = Config::Manager::instance();
    manager.init(engine);



    LOG_INFO("初始化完成");
}
