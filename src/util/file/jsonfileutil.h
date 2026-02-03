#ifndef JSONFILEUTIL_H
#define JSONFILEUTIL_H

#include <QFile>
#include <QJsonDocument>

/**
 * @brief json工具类
 *
 */
class JsonFileUtil
{
public:    
    /**
     * @brief 类对象转Json文件，写入文件当中。
     * 只能转一级类对象。
     *
     * @param file           待写入的json文件位置
     * @param object         待读取的类
     * @return bool          写入失败则返回false
     */
    static bool ojectToJson(QFile& file, QObject& object);

    /**
     * @brief Json文件转类对象，从文件中读取。
     * 只能转一级Json文件
     *
     * @param file           待读取的json文件位置
     * @param object         待写入的类
     * @return bool          读取失败则返回false
     */
    static bool jsonToObject(QFile& file, QObject& object);

private:
    /**
     * @brief 读取json文件
     *
     * @param file          待打开的文件
     * @param jsonDocument  待写入的Json文档
     * @return bool 是否成功
     */
    static bool readJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 写json文件
     *
     * @param file          待打开的文件
     * @param jsonDocument  待写入的Json文档
     * @return bool 是否成功
     */
    static bool writeJsonDocument(QFile& file, QJsonDocument& jsonDocument);

    /**
     * @brief 追加写json文件
     *
     * @param file          待打开的文件
     * @param jsonDocument  待写入的Json文档
     * @return bool 是否成功
     */
    static bool appendJsonDocument(QFile& file, QJsonDocument& jsonDocument);
};

#endif // JSONFILEUTIL_H
