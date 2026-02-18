#include <QtQuick>
#include <QQuickStyle>

#include "logger.h"
#include "src/util/config/manager.h"
#include "windowmanager.h"
#include <src/util/save/manager.h>

void initial(QQmlApplicationEngine& engine);

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickStyle::setStyle("Basic");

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

    Config::Manager& cfgManager = Config::Manager::instance();
    cfgManager.init(engine);

    WindowManager& windowManager = WindowManager::instance();
    windowManager.init(engine);

    quint64 id = Save::Manager::instance().saveSave("test");

    qDebug() << Save::Manager::instance().lordSave(id);

    LOG_INFO("初始化完成");
}
