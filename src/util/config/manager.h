#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "./src/core/enumlist.h"

#include "system.h"
#include "user.h"

/**
 * @brief 配置管理中心 (单例类)
 * 负责统一调度 System 和 User 模块的初始化、读写操作，并负责将对象挂载至 QML 上下文。
 */
namespace Config {

class Manager : public QObject {
    Q_OBJECT

public:
    /**
     * @brief 获取 Manager 单例实例
     */
    static Manager &instance();

    /**
     * @brief 初始化配置环境
     * 将 Manager 及各子配置模块注册到 QML 上下文，使 QML 能够通过 cfgManager 等名称直接访问。
     * @param engine QML 引擎实例
     * @return bool 初始化是否成功
     */
    bool init(QQmlApplicationEngine &engine);

    /**
     * @brief 利用序列化字典初始化 QObject 属性
     * 遍历对象的所有 Q_PROPERTY，根据 initSerial 提供的键值对进行“铺底”赋值。
     * @param object 待初始化的对象
     * @param initSerial 包含属性名与默认值的哈希表
     */
    void initObject(QObject &object, QHash<QString, QVariant> initSerial);

    /**
     * @brief 利用序列化字典初始化 QObject 属性
     * 遍历对象的所有 Q_PROPERTY，根据 initSerial 提供的键值对进行“铺底”赋值。
     * 重载函数。
     *
     * @param type 配置类型 (user等)
     */
    Q_INVOKABLE void initObject(EnumList::ConfigType type);

    /**
     * @brief 注销/取消初始化
     * 标记初始化状态为 false。
     */
    void deinit();

    /**
     * @brief 检查 Manager 是否已完成初始化
     */
    bool isInitialized();

    /**
     * @brief 读取指定类型的配置
     * 逻辑：先根据 System 提供的序列初始化默认值，再尝试从 JSON 文件中读取用户修改后的配置。
     * @param type 配置类型 (user等)
     */
    Q_INVOKABLE void readConfig(EnumList::ConfigType type);

    /**
     * @brief 将指定类型的配置写入文件
     * 将内存中当前的对象属性状态序列化并保存到磁盘 JSON 文件。
     * @param type 配置类型
     */
    Q_INVOKABLE void writeConfig(EnumList::ConfigType type);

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

#endif // CONFIG_MANAGER_H
