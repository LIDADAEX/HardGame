#ifndef JSONFILEUTIL_H
#define JSONFILEUTIL_H

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaType>
#include <QVariantList>

/**
 * @class JsonFileUtil
 * @brief 基于 Qt 元对象系统 (Meta-Object System) 的通用 JSON 序列化工具类
 * * 本工具通过反射机制实现 C++ 对象与 JSON 的自动化转换。
 * * ### 核心特性：
 * - **自动映射**：利用 `Q_PROPERTY` 宏自动提取和填充属性。
 * - **递归嵌套**：支持 `QObject*` 属性的深度递归转换。
 * - **复杂容器**：支持 `QList<T>`、`QStringList` 以及嵌套数组（如 `QList<QList<int>>`）。
 * - **内存管理**：在反序列化过程中，能自动为新创建的对象设置 Parent，并清理旧数据防止泄漏。
 * - **泛型转换**：提供模板工具，解决 Qt 默认无法在 `QVariantList` 与自定义 `QList<T>` 间转换的问题。
 */
class JsonFileUtil {
public:
    /**
     * @brief 将 QObject 对象序列化为 JSON 文件
     * @param file 目标文件（需具备写权限）
     * @param object 源对象（须包含 Q_OBJECT 宏并定义了 Q_PROPERTY）
     * @return 转换并写入成功返回 true，否则返回 false
     */
    static bool classToJson(QFile& file, QObject& object);

    /**
     * @brief 从 JSON 文件读取数据并填充到现有的 QObject 对象中
     * @param file 源 JSON 文件
     * @param object 目标对象，其属性将被 JSON 中的对应字段覆盖
     * @return 解析并填充成功返回 true
     */
    static bool jsonToClass(QFile& file, QObject& object);

    /**
     * @brief 注册自定义类型的列表转换器
     * @tparam T 需要支持列表转换的底层类型（如 User* 或 quint16）
     * @param name 类型的字符串名称（如 "QList<User*>"），需与 Q_PROPERTY 中的定义一致
     * * @note 由于 Qt 的 QVariant::value<QList<T>>() 默认不支持从 QVariantList 转换，
     * 在使用自定义类型的 QList 属性前，必须调用此函数进行注册。
     * 本函数支持递归，即注册了 T 后，再注册 QList<T> 即可实现多维数组支持。
     */
    template<typename T>
    static void registerListConverter(const char* name) {
        qRegisterMetaType<QList<T>>(name);
        QMetaType::registerConverter<QVariantList, QList<T>>([](const QVariantList& list) {
            QList<T> result;
            result.reserve(list.size());
            for (const QVariant& v : list) {
                // 利用 QVariant 的自动转换能力处理每个元素
                result << v.value<T>();
            }
            return result;
        });
    }

private:
    /**
     * @brief 读取文件并尝试解析为 JSON 文档
     * @param file 已指定路径的文件对象
     * @param jsonDocument 输出参数，解析成功后的文档
     * @return 格式正确且文件可读返回 true
     */
    static bool readJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 将 JSON 文档序列化为文本并写入文件（覆盖模式）
     * @param file 目标文件
     * @param jsonDocument 待写入的 JSON 内容
     * @return 写入完成返回 true
     */
    static bool writeJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 以追加模式写入 JSON 数据
     * @warning 谨慎使用：标准 JSON 解析器通常无法读取包含多个 JSON 根对象的文本文件。
     * @param file 目标文件
     * @param jsonDocument 待追加的内容
     * @return 写入成功返回 true
     */
    static bool appendJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 解析容器类型字符串并获取其内部元素的元类型
     * @param typeName 类型全名，如 "QList<int>" 或 "QStringList"
     * @return 内部元素的 QMetaType，若解析失败则返回无效类型
     */
    static QMetaType getInnerType(const QString& typeName);

    /**
     * @brief [核心递归] 将 JSON 数组转换为 QVariantList 容器
     * @note 会根据 listType 自动识别元素类型。若元素为指针类型，将自动创建对象并设置 parent。
     * @param array 输出参数，转换后的变量列表
     * @param jsonArray 输入参数，源 JSON 数组数据
     * @param listType 容器的元类型（例如 QList<User*> 的元类型）
     * @param parent 为新创建的子对象指定的父对象（用于内存管理）
     */
    static void arrayToClass(QVariantList& array,
                             const QJsonArray& jsonArray,
                             const QMetaType& listType,
                             QObject* const parent = nullptr);

    /**
     * @brief [核心递归] 将 QJsonObject 的键值对深度填充到 QObject 对象属性中
     * @param object 目标类对象
     * @param jsonObject 源 JSON 对象
     */
    static void objectToClass(QObject& object, const QJsonObject& jsonObject);

    /**
     * @brief [核心递归] 将 QObject 对象及其嵌套子对象提取为 QJsonObject
     * @param object 源类对象
     * @return 包含对象所有有效属性的 QJsonObject
     */
    static QJsonObject classToObject(QObject& object);

    /**
     * @brief [核心递归] 将 QVariantList 转换为 QJsonArray
     * @param array 源变量列表
     * @param itemType 列表内元素的元类型（用于处理空列表时的类型探测）
     * @return 转换后的 JSON 数组
     */
    static QJsonArray classToArray(QVariantList& array, QMetaType itemType);
};

#endif // JSONFILEUTIL_H
