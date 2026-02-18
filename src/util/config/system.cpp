#include "system.h"

namespace Config {

/**
 * @brief 根据类型返回对应的初始化字典
 */
const QHash<QString, QVariant> &System::initSerial(EnumList::ConfigType type) const {
    QHash<QString, QVariant> _initSerial;
    switch (type) {
    case EnumList::ConfigType::User:
        return initSerialUser;
        break;
    }
}

/**
 * @brief 构造函数：在此处定义所有模块的“出厂设置”
 */
System::System()
    : QObject()
    , initSerialUser{{"fontFamilies", QStringList{"微软雅黑", "Times New Roman"}},
                     {"fontSize", 16},
                     {"fontWeight", 200},
                     {"lineHeight", 2.0},
                     {"isDark", true}} {}
System &System::instance() {
    static System _instance;
    return _instance;
}

QString System::savePath() const {
    return m_savePath;
}

} // namespace Config
