#ifndef ENUMLIST_H
#define ENUMLIST_H

#include <QtQml>

class EnumList : public QObject
{
    Q_OBJECT

    QML_ELEMENT
    QML_SINGLETON
public:
    enum class WindowType : quint16{
        Uninit,
        Last,
        Welcome,
        Setting,
        Archive,
        Game,
        Status,
        Inventory,
        Skill,
        Battle,
        Pause
    };

    enum class ConfigType : quint16{
        User,
    };

    static EnumList &instance();
    static EnumList* create(QQmlEngine *, QJSEngine *) {
        return &instance(); // 返回同一个实例
    }

    Q_ENUM(WindowType)
    Q_ENUM(ConfigType)

private:
    EnumList();
    ~EnumList() = default;
    EnumList(const EnumList &) = delete;
    EnumList &operator=(const EnumList &) = delete;

signals:
};

#endif // ENUMLIST_H
