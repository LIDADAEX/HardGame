#include "system.h"

namespace Config {

const QHash<QString, QVariant>& System::initSerial(ConfigType type) const
{
    QHash<QString, QVariant> _initSerial;
    switch(type){
    case user:
        return initSerialUser;
        break;
    }
}

System::System()
    : QObject(),
    initSerialUser{
        {"fontFamilies", QStringList{"微软雅黑","Times New Roman"}},
        {"fontSize", 16},
        {"fontWeight", 200},
        {"lineHight", 2.0}}
{}
} // namespace Config
