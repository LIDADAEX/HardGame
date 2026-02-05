#ifndef SYSTEM_H
#define SYSTEM_H

#include <QObject>
#include <QHash>
#include <QVariant>

namespace Config {

enum ConfigType{
    user,
};

class System : public QObject
{
    Q_OBJECT

public:
    static System& instance(){
        static System _instance;
        return _instance;
    }

    Q_PROPERTY(QString appName MEMBER m_appName CONSTANT)
    Q_PROPERTY(QString appVersion MEMBER m_appVersion CONSTANT)
    Q_PROPERTY(quint32 appVersionNumber MEMBER m_appVersionNumber CONSTANT)

    const QHash<QString, QVariant>& initSerial(ConfigType type) const;

private:
    System();
    ~System() = default;
    System(const System&) = delete;
    System& operator= (const System&) = delete;

    const QString m_appName = "困难游戏";
    const QString m_appVersion = "0.0.1";
    const quint32 m_appVersionNumber = 1;

    const QHash<QString, QVariant> initSerialUser;

signals:
};

} // namespace Config

#endif // SYSTEM_H
