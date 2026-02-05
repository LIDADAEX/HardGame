#include "manager.h"
#include "src/util/file/jsonfileutil.h"
#include "src/core/logger.h"

namespace Config {

Manager::Manager()
    : QObject(), m_system(System::instance()), m_user(User::instance()){
    m_systemFilePath  = "./res/config/system.json";
    m_userFilePath  = "./res/config/user.json";
};

bool Manager::isInitialized() {
    return m_isInitialized;
}

Manager &Manager::instance() {
    static Manager _instance;
    return _instance;
}

void Manager::deinit()
{
    m_isInitialized = false;
}

bool Manager::init(QQmlApplicationEngine &engine)
{
    engine.rootContext()->setContextProperty("cfgManager", &Manager::instance());
    engine.rootContext()->setContextProperty("cfgSystem", &m_system);
    engine.rootContext()->setContextProperty("cfgUser", &m_user);
    m_isInitialized = true;

    return true;
}

void Manager::initObject(QObject& object, QHash<QString, QVariant> initSerial)
{
    const QMetaObject *metaObject = object.metaObject();
    for (int i = 0; i < metaObject->propertyCount(); i++) {
        QMetaProperty property = metaObject->property(i);
        QString name = QString::fromUtf8(property.name());
        if (name == "objectName") continue;
        QVariant value = initSerial.value(name);
        if(value.isNull()){
            LOG_WARNING(QString("%1 属性不存在").arg(name));
            continue;
        }
        object.setProperty(name.toUtf8().constData(), value);
    }
}

void Manager::readConfig(ConfigType type)
{
    if(!m_isInitialized){
        LOG_WARNING("未初始化的读取");
    }

    QFile configFile;
    bool isread;
    QString typeName;
    switch(type)
    {
    case ConfigType::user:
        configFile.setFileName(m_userFilePath);
        initObject(m_user, m_system.initSerial(ConfigType::user));
        isread = JsonFileUtil::jsonToClass(configFile, m_user);
        typeName = "User";
        break;
    }

    if(!isread)
        LOG_WARNING(QString("%1配置读取失败，使用默认值").arg(typeName));
}

void Manager::writeConfig(ConfigType type)
{
    if(!m_isInitialized){
        LOG_WARNING("未初始化的写入");
    }
    QFile configFile;
    bool isread;
    QString typeName;
    switch(type)
    {
    case ConfigType::user:
        configFile.setFileName(m_userFilePath);
        isread = JsonFileUtil::jsonToClass(configFile, m_user);
        typeName = "User";
        break;
    }

    if(!isread)
        LOG_WARNING(QString("%1配置写入失败").arg(typeName));
}

} // namespace Config
