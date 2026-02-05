#ifndef MANAGER_H
#define MANAGER_H

#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "system.h"
#include "user.h"

namespace Config {

class Manager : public QObject
{
    Q_OBJECT

public:
    static Manager &instance();

    bool init(QQmlApplicationEngine& engine);   // 初始化函数
    void initObject(QObject& object, QHash<QString, QVariant> initSerial);
    void deinit(); // 取消初始化函数
    bool isInitialized();

    void readConfig(ConfigType type);
    void writeConfig(ConfigType type);

private:
    Manager();
    ~Manager() = default;
    Manager(const Manager &) = delete;
    Manager &operator=(const Manager &) = delete;

    bool m_isInitialized = false;

    QString m_systemFilePath;
    QString m_userFilePath;

    System &m_system;
    User &m_user;

signals:
};

} // namespace Config

#endif // MANAGER_H
