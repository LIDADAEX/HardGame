#include "manager.h"
#include "global.h"

#include <src/core/logger.h>
#include <src/util/config/manager.h>
#include <src/util/file/fileutil.h>
#include <src/util/file/jsonfileutil.h>

namespace Save {

Normal *Manager::lordSave(quint64 id) {
    Normal *save = nullptr;

    QString saveFileName = Config::System::instance().savePath() + QString::number(id, 16)
                           + ".json";

    QFile saveFile(saveFileName);
    save = new Normal();
    JsonFileUtil::jsonToClass(saveFile, *save);
    return save;
}

QList<Tiny *> Manager::lordTinySave() {
    QFile globalFile(Config::System::instance().savePath() + "global.json");
    Global &global = Global::instance();

    if (globalFile.exists()) {
        JsonFileUtil::jsonToClass(globalFile, global);
        return global.tinySave();
    } else
        return QList<Tiny *>();
}

quint64 Manager::saveSave(QString name) {
    Tiny *tinySave = new Tiny();
    Normal save;

    QDateTime dateTime = QDateTime::currentDateTime();
    quint64 id = QRandomGenerator::global()->generate64();
    QFile saveFile(Config::System::instance().savePath() + QString::number(id, 16) + ".json");
    QFile globalFile(Config::System::instance().savePath() + "global.json");
    Global &global = Global::instance();

    while (saveFile.exists()) {
        id = QRandomGenerator::global()->generate64();
        saveFile.setFileName(Config::System::instance().savePath() + QString::number(id, 16)
                             + ".json");
    }

    tinySave->setId(id);
    tinySave->setDateTime(dateTime);
    tinySave->setName(name);

    auto tinySaveList = Global::instance().tinySave();
    tinySaveList.append(tinySave);
    qDebug() << tinySaveList;
    global.setTinySave(tinySaveList);
    qDebug() << global.tinySave().first()->id();

    JsonFileUtil::classToJson(saveFile, save);
    JsonFileUtil::classToJson(globalFile, global);
    //这里有问题！

    return id;
}

Manager::Manager()
    : QObject() {
    if (!FileUtil::dirCreat(Config::System::instance().savePath()))
        LOG_ERROR(QString("路径创建失败").arg(Config::System::instance().savePath()));

    qRegisterMetaType<Save::Tiny *>("Save::Tiny *");
    qRegisterMetaType<Save::Tiny>("Save::Tiny");
    JsonFileUtil::registerListConverter<Save::Tiny *>("Save::Tiny *");
    JsonFileUtil::registerListConverter<QList<Save::Tiny *>>("QList<Save::Tiny *>");

    Manager::lordTinySave();
};
} // namespace Save
