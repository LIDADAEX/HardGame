#include "manager.h"
#include "src/core/logger.h"
#include "src/util/file/jsonfileutil.h"

namespace Config {

Manager::Manager()
    : QObject()
    , m_system(System::instance())
    , m_user(User::instance()) {
    m_systemFilePath = "./res/config/system.json";
    m_userFilePath = "./res/config/user.json";
};

bool Manager::isInitialized() {
    return m_isInitialized;
}

Manager &Manager::instance() {
    static Manager _instance;
    return _instance;
}

void Manager::deinit() {
    m_isInitialized = false;
}

bool Manager::init(QQmlApplicationEngine &engine) {
    engine.rootContext()->setContextProperty("cfgManager", &Manager::instance());
    engine.rootContext()->setContextProperty("cfgSystem", &m_system);
    engine.rootContext()->setContextProperty("cfgUser", &m_user);
    m_isInitialized = true;

    return true;
}

void Manager::initObject(QObject &object, QHash<QString, QVariant> initSerial) {
    const QMetaObject *metaObject = object.metaObject();
    for (int i = 0; i < metaObject->propertyCount(); i++) {
        QMetaProperty property = metaObject->property(i);
        QString name = QString::fromUtf8(property.name());

        // 过滤 Qt 内置的 objectName 属性
        if (name == "objectName")
            continue;
        QVariant value = initSerial.value(name);

        // 如果 initSerial 里找不到该属性的默认值，记录警告并跳过
        if (value.isNull()) {
            LOG_WARNING(QString("%1 默认属性不存在").arg(name));
            continue;
        }
        object.setProperty(name.toUtf8().constData(), value);
    }
}

void Manager::initObject(EnumList::ConfigType type) {
    switch (type) {
    case EnumList::ConfigType::User:
        initObject(m_user, m_system.initSerial(type));
        break;
    }
}

void Manager::readConfig(EnumList::ConfigType type) {
    if (!m_isInitialized) {
        LOG_WARNING("尝试在未初始化的情况下读取配置");
    }

    QFile configFile;
    bool isread;
    QString typeName;

    initObject(type);

    switch (type) {
    case EnumList::ConfigType::User:
        configFile.setFileName(m_userFilePath);
        isread = JsonFileUtil::jsonToClass(configFile, m_user);
        typeName = "User";
        break;
    }

    if (!isread)
        LOG_WARNING(QString("%1配置读取失败，系统将继续维持默认值").arg(typeName));
}

void Manager::writeConfig(EnumList::ConfigType type) {
    if (!m_isInitialized) {
        LOG_WARNING("尝试在未初始化的情况下写入配置");
    }
    QFile configFile;
    bool isread;
    QString typeName;
    switch (type) {
    case EnumList::ConfigType::User:
        configFile.setFileName(m_userFilePath);
        isread = JsonFileUtil::classToJson(configFile, m_user);
        typeName = "User";
        break;
    }

    if (!isread)
        LOG_WARNING(QString("%1配置保存失败").arg(typeName));
}

} // namespace Config
