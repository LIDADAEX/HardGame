#include "jsonfileutil.h"
#include "fileutil.h"
#include "src/core/logger.h"

#include <QFileInfo>
#include <QMetaProperty>
#include <QMetaSequence>
#include <QMetaType>
#include <QSequentialIterable>

// --- 内部辅助函数实现 ---

/**
 * @brief 解析 C++ 模板字符串提取内部类型
 * 例如：将 "QList<User*>" 转换为 User* 的元类型
 */
QMetaType JsonFileUtil::getInnerType(const QString &typeName) {
    if (typeName == "QVariantList")
        return QMetaType::fromName("QVariant");
    if (typeName == "QStringList")
        return QMetaType::fromName("QString");

    int pos = typeName.indexOf('<');
    int posBack = typeName.lastIndexOf('>');
    if (pos != -1 && posBack > pos) {
        // 提取 < > 之间的内容并去除首尾空格
        QByteArray subName = typeName.mid(pos + 1, posBack - pos - 1).trimmed().toUtf8();
        return QMetaType::fromName(subName);
    }
    return QMetaType();
}

// --- 文件 I/O 逻辑 ---

bool JsonFileUtil::readJsonDocument(QFile &file, QJsonDocument &jsonDocument) {
    if (!FileUtil::fileOpen(file, QIODeviceBase::ReadOnly)) {
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }
    QJsonParseError jsonParseError;
    QJsonDocument jsonDocumentTemp = QJsonDocument::fromJson(file.readAll(), &jsonParseError);
    file.close();

    if (jsonParseError.error != QJsonParseError::NoError) {
        LOG_WARNING(QString("json文件 %1 解析失败").arg(file.fileName()));
        return false;
    }
    jsonDocument = jsonDocumentTemp;
    return true;
}

bool JsonFileUtil::writeJsonDocument(QFile &file, QJsonDocument &jsonDocument) {
    if (!FileUtil::fileOpen(file, QIODeviceBase::WriteOnly)) {
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }
    file.write(jsonDocument.toJson());
    file.close();
    return true;
}

bool JsonFileUtil::appendJsonDocument(QFile &file, QJsonDocument &jsonDocument) {
    if (!FileUtil::fileOpen(file, QIODeviceBase::WriteOnly | QIODeviceBase::Append)) {
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }
    file.write(jsonDocument.toJson());
    file.close();
    return true;
}

// --- 业务层接口 ---

bool JsonFileUtil::classToJson(QFile &file, QObject &object) {
    QJsonDocument jsonDocument(classToObject(object));
    return writeJsonDocument(file, jsonDocument);
}

bool JsonFileUtil::jsonToClass(QFile &file, QObject &object) {
    QJsonDocument jsonDocument;
    if (!readJsonDocument(file, jsonDocument))
        return false;
    if (!jsonDocument.isObject())
        return false;
    objectToClass(object, jsonDocument.object());
    return true;
}

// --- 反序列化核心 (JSON -> Class) ---

void JsonFileUtil::objectToClass(QObject &object, const QJsonObject &jsonObject) {
    for (auto it = jsonObject.begin(); it != jsonObject.end(); it++) {
        QString key = it.key();
        QJsonValue jsonValue = it.value();
        // 通过元对象系统获取属性的当前值
        QVariant propValue = object.property(key.toUtf8().constData());

        if (jsonValue.isArray()) {
            if (propValue.canView<QSequentialIterable>()
                && propValue.typeId() != qMetaTypeId<QString>()) {
                // 将现有容器数据拷贝到列表，准备填充
                QSequentialIterable iterable = propValue.value<QSequentialIterable>();
                QVariantList subArray;
                for (const QVariant &i : iterable)
                    subArray.append(i);

                arrayToClass(subArray, jsonValue.toArray(), propValue.metaType(), &object);
                propValue.setValue(subArray);

                if (!object.setProperty(key.toUtf8().constData(), propValue))
                    LOG_WARNING(QString("属性 %1 赋值失败").arg(key));
            }
        } else if (jsonValue.isObject()) {
            if (propValue.canConvert<QObject *>()) {
                QObject *subObject = propValue.value<QObject *>();
                if (subObject)
                    subObject->deleteLater(); // 清理旧对象

                // 根据元类型动态创建新对象并建立父子关系
                QString objectTypeName = QString(propValue.typeName()).remove('*');
                QMetaType subObjectType = QMetaType::fromName(objectTypeName.toUtf8());
                subObject = static_cast<QObject *>(subObjectType.create());
                if (subObject) {
                    subObject->setParent(&object);
                    objectToClass(*subObject, jsonValue.toObject());
                    propValue.setValue(subObject);
                    object.setProperty(key.toUtf8().constData(), propValue);
                } else
                    LOG_WARNING(QString("%1 类型未注册或无法实例化").arg(objectTypeName));
            }
        } else {
            // 基本类型直接通过 QVariant 自动转换赋值
            object.setProperty(key.toUtf8().constData(), jsonValue.toVariant());
        }
    }
}

void JsonFileUtil::arrayToClass(QVariantList &array,
                                const QJsonArray &jsonArray,
                                const QMetaType &listType,
                                QObject *const parent) {
    // 使用统一的类型解析函数
    QMetaType subType = getInnerType(listType.name());
    if (!subType.isValid()) {
        LOG_WARNING(QString("无法识别容器内部类型: %1").arg(listType.name()));
        return;
    }

    bool isPointer = subType.flags() & QMetaType::IsPointer;
    // 预清理指针对象，防止覆盖时内存泄漏
    if (isPointer) {
        for (const QVariant &v : array) {
            if (v.canConvert<QObject *>()) {
                if (QObject *obj = v.value<QObject *>())
                    obj->deleteLater();
            }
        }
    }
    array.clear();

    for (const QJsonValue &it : jsonArray) {
        if (it.isArray()) {
            QVariantList subArray;
            arrayToClass(subArray, it.toArray(), subType, parent);
            array.append(QVariant::fromValue(subArray));
        } else if (it.isObject()) {
            if (isPointer) {
                QString objectTypeName = QString(subType.name()).remove('*');
                QMetaType subObjectType = QMetaType::fromName(objectTypeName.toUtf8());
                QObject *subObject = static_cast<QObject *>(subObjectType.create());
                if (subObject) {
                    subObject->setParent(parent);
                    objectToClass(*subObject, it.toObject());
                    array.append(QVariant::fromValue(subObject));
                } else
                    LOG_WARNING(QString("%1 类型未注册或无法实例化").arg(objectTypeName));
            }
        } else {
            array.append(it.toVariant());
        }
    }
}

// --- 序列化核心 (Class -> JSON) ---

QJsonObject JsonFileUtil::classToObject(QObject &object) {
    QJsonObject jsonObject;
    const QMetaObject *meta = object.metaObject();

    for (int i = 0; i < meta->propertyCount(); i++) {
        QMetaProperty prop = meta->property(i);
        QString name = QString::fromUtf8(prop.name());
        if (name == "objectName")
            continue;

        QVariant value = prop.read(&object);

        if (value.canView<QSequentialIterable>() && value.typeId() != qMetaTypeId<QString>()) {
            // 处理数组/容器
            QSequentialIterable iterable = value.value<QSequentialIterable>();
            QVariantList subArray;
            for (const QVariant &v : iterable)
                subArray.append(v);

            // 获取内部类型
            QMetaType subType = getInnerType(value.typeName());
            jsonObject[name] = classToArray(subArray, subType);
        } else if (value.canConvert<QObject *>()) {
            // 处理嵌套对象
            if (QObject *sub = value.value<QObject *>())
                jsonObject[name] = classToObject(*sub);
        } else {
            // 处理基本类型
            jsonObject[name] = QJsonValue::fromVariant(value);
        }
    }
    return jsonObject;
}

QJsonArray JsonFileUtil::classToArray(QVariantList &array, QMetaType itemType) {
    QJsonArray jsonArray;
    if (array.isEmpty())
        return jsonArray;

    // 探测数组元素特性：是否为嵌套数组或对象指针
    bool isArray, isPointer, canCoverQObject;
    QVariant probe = (array.first().isValid() && !array.first().isNull()) ? array.first()
                                                                          : QVariant(itemType);

    isArray = probe.canConvert<QVariantList>() && !probe.canConvert<QString>();
    isPointer = probe.metaType().flags() & QMetaType::IsPointer;
    canCoverQObject = probe.canConvert<QObject *>();

    for (const QVariant &it : array) {
        if (isArray) {
            // 递归转换嵌套数组
            QSequentialIterable iterable = it.value<QSequentialIterable>();
            QVariantList subList;
            for (const QVariant &v : iterable)
                subList.append(v);

            // 解析子类型
            QMetaType subType = getInnerType(it.typeName());
            jsonArray.append(classToArray(subList, subType));
        } else if (isPointer && canCoverQObject) {
            // 递归转换对象指针
            if (QObject *sub = it.value<QObject *>())
                jsonArray.append(classToObject(*sub));
            else
                jsonArray.append(QJsonValue::Null);
        } else {
            // 基本值直接转换
            jsonArray.append(QJsonValue::fromVariant(it));
        }
    }
    return jsonArray;
}
