#ifndef CONFIG_SYSTEM_H
#define CONFIG_SYSTEM_H

#include <QHash>
#include <QObject>
#include <QVariant>

#include "./src/core/enumlist.h"

namespace Config {

/**
 * @brief 配置类型枚举
 */

/**
 * @brief 系统信息与默认值管理类 (单例)
 * 1. 存储软件自身的静态信息（名称、版本等）。
 * 2. 持有各模块的“出厂配置”字典（initSerial），用于初始化新配置文件。
 */
class System : public QObject {
    Q_OBJECT

public:
    /**
     * @brief 获取 System 模块单例
     */
    static System &instance();

    // --- 软件元数据属性 (QML 可直接访问) ---
    // 标记为 CONSTANT 因为软件运行期间名称和版本通常不会改变
    Q_PROPERTY(QString appName MEMBER m_appName CONSTANT)
    Q_PROPERTY(QString appVersion MEMBER m_appVersion CONSTANT)
    Q_PROPERTY(quint32 appVersionNumber MEMBER m_appVersionNumber CONSTANT)

    Q_PROPERTY(QString savePath READ savePath CONSTANT)

    /**
     * @brief 获取特定配置类型的初始序列（默认值表）
     * @param type 配置类型
     * @return 包含默认属性名与值的哈希表引用
     */
    const QHash<QString, QVariant> &initSerial(EnumList::ConfigType type) const;

    QString savePath() const;

private:
    System();
    ~System() = default;
    System(const System &) = delete;
    System &operator=(const System &) = delete;

    // 预定义的各模块默认配置表
    const QHash<QString, QVariant> initSerialUser;

    // 软件静态信息
    const QString m_appName = "困难游戏";
    const QString m_appVersion = "0.0.1";
    const quint32 m_appVersionNumber = 1;

    const QString m_savePath = "./save/";

signals:
};

} // namespace Config

#endif // CONFIG_SYSTEM_H
