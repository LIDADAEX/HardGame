#ifndef JSONFILEUTIL_H
#define JSONFILEUTIL_H

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

/**
 * @brief 基于 Qt 元对象系统的 JSON 序列化工具类
 * 本工具利用 Q_PROPERTY 宏实现 C++ 对象与 JSON 数据的双向转换。
 * 支持基本类型、嵌套的 QObject 对象，并能自动处理递归映射。
 */
class JsonFileUtil
{
public:
    /**
     * @brief 将类对象及其子对象序列化为 JSON 文件
     * @param file   目标文件对象（需指定路径）
     * @param object 待转换的源对象（需继承自 QObject 并带有 Q_OBJECT 宏）
     * @return bool  写入成功返回 true，文件打开失败或对象异常返回 false
     */
    static bool classToJson(QFile& file, QObject& object);

    /**
     * @brief 从 JSON 文件读取内容并填充到类对象中
     * @param file   源 JSON 文件对象
     * @param object 待填充的目标对象
     * @return bool  读取并解析成功返回 true
     */
    static bool jsonToClass(QFile& file, QObject& object);

    static void arrayToClass(QVariantList &array, const QJsonArray &jsonArray, const QMetaType &listType);

    /**
     * @brief 将 QJsonObject 的键值对映射到类对象的属性中
     * @note  支持递归：若属性为 QObject* 类型且 JSON 对应字段为 Object，将自动向下填充
     * @param object     目标类对象
     * @param jsonObject 源 JSON 对象数据
     */
    static void objectToClass(QObject& object, const QJsonObject& jsonObject);

    /**
     * @brief 将类对象转换为 QJsonObject
     * @note  会自动扫描 Q_PROPERTY，若发现嵌套 QObject* 则递归转换
     * @param object      源类对象
     * @return QJsonObject 转换后的 JSON 对象
     */
    static QJsonObject classToObject(QObject& object);

    static QJsonArray classToArray(QVariantList &array);

    template<typename T>
    static void registerListConverter(const char* name){
        qRegisterMetaType<QList<T>>(name);
        QMetaType::registerConverter<QVariantList, QList<T>>([](const QVariantList &list) {
            QList<T> result;
            result.reserve(list.size());
            for (const QVariant &v : list) {
                // 这里利用 QVariant 的强转能力处理 T
                result << v.value<T>();
            }
            return result;
        });
    }

private:
    /**
     * @brief 读取并解析 JSON 文件为 QJsonDocument
     * @param file           待读取的文件
     * @param jsonDocument   解析后的文档输出
     * @return bool          文件打开失败或 JSON 格式错误返回 false
     */
    static bool readJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 将 QJsonDocument 完整写入文件（覆盖模式）
     * @param file           待写入的文件
     * @param jsonDocument   待保存的 Json 文档
     * @return bool          写入是否成功
     */
    static bool writeJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 以追加模式写入 JSON 数据
     * @warning 注意：标准 JSON 文件通常不支持简单的追加，此方法多用于日志或特殊格式
     * @param file           待操作的文件
     * @param jsonDocument   待追加的 Json 文档
     * @return bool          是否成功
     */
    static bool appendJsonDocument(QFile& file, QJsonDocument& jsonDocument);
};

#endif // JSONFILEUTIL_H
