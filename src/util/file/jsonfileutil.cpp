#include "jsonfileutil.h"
#include "fileutil.h"
#include "src/core/logger.h"
#include <QFileInfo>
#include <QMetaProperty>

bool JsonFileUtil::readJsonDocument(QFile& file, QJsonDocument& jsonDocument)
{
    if(!FileUtil::fileOpen(file, QIODeviceBase::ReadOnly)){
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }

    QJsonParseError jsonParseError;
    QJsonDocument jsonDocumentTemp = QJsonDocument::fromJson(file.readAll(), &jsonParseError);
    file.close();

    if(jsonParseError.error != QJsonParseError::NoError){
        LOG_WARNING(QString("json文件 %1 解析失败").arg(file.fileName()));
        return false;
    }

    jsonDocument = jsonDocumentTemp;
    return true;
}

bool JsonFileUtil::writeJsonDocument(QFile& file, QJsonDocument& jsonDocument)
{
    if(!FileUtil::fileOpen(file, QIODeviceBase::WriteOnly)){
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }

    file.write(jsonDocument.toJson());
    file.close();

    return true;
}

bool JsonFileUtil::appendJsonDocument(QFile& file, QJsonDocument &jsonDocument)
{
    if(!FileUtil::fileOpen(file, QIODeviceBase::WriteOnly | QIODeviceBase::Append)){
        LOG_WARNING(QString("json文件 %1 打开失败").arg(file.fileName()));
        return false;
    }

    file.write(jsonDocument.toJson());
    file.close();
    return true;
}

bool JsonFileUtil::classToJson(QFile &file, QObject &object)
{
    QJsonDocument jsonDocument(classToObject(object));
    return writeJsonDocument(file, jsonDocument);
}

bool JsonFileUtil::jsonToClass(QFile &file, QObject &object)
{
    QJsonDocument jsonDocument;
    if(!readJsonDocument(file, jsonDocument)) return false;
    if(!jsonDocument.isObject()) return false;
    QJsonObject jsonObject = jsonDocument.object();
    objectToClass(object, jsonObject);
    return true;
}

void JsonFileUtil::objectToClass(QObject &object, const QJsonObject &jsonObject)
{
    for (auto it = jsonObject.begin(); it != jsonObject.end(); it++) {
        QString key = it.key();
        QJsonValue jsonValue = it.value();
        // 1. 如果这个 JSON 值是一个对象，说明需要递归
        if (jsonValue.isObject()) {
            // 获取当前 C++ 对象中对应的属性值（期望是一个 QObject*）
            QVariant propValue = object.property(key.toUtf8().constData());

            if (propValue.canConvert<QObject*>()) {
                QObject* subObject = propValue.value<QObject*>();

                if (subObject) {
                    QJsonObject jsonObject = jsonValue.toObject();
                    objectToClass(*subObject, jsonObject);
                }
                else
                {
                    LOG_WARNING(QString("%1 未初始化，已跳过。").arg(key));
                }
            }
            else
            {
                LOG_WARNING(QString("%1 不是有效的类对象，已跳过。").arg(key));
            }
        }
        // 2. 否则是普通属性，直接赋值
        else {
            // setProperty 会处理 int, bool, string, double 的转换
            bool success = object.setProperty(key.toUtf8().constData(), jsonValue.toVariant());
            LOG_DEBUG(QString("Key:%1 %2").arg(key.toUtf8().constData()).arg(success ? "成功" : "失败"));
        }
    }
}

void JsonFileUtil::arrayToClass(QVariantList &array, const QJsonArray &jsonArray)
{
    for(auto i = jsonArray.constBegin(); i != jsonArray.constEnd(); i ++){
        if(i->isArray())
        {
            QVariantList subArray;
            arrayToClass(subArray, i->toArray());
            array.append(QVariant::fromValue(subArray));
        }
    }
}

QJsonObject JsonFileUtil::classToObject(QObject &object)
{
    QJsonObject jsonObject;
    const QMetaObject *metaObject = object.metaObject();

    for (int i = 0; i < metaObject->propertyCount(); i++) {
        QMetaProperty property = metaObject->property(i);
        if(property.isConstant()) continue;
        QString name = QString::fromUtf8(property.name());

        // 舍弃 QT 自带的属性
        if (name == "objectName") continue;

        QVariant value = property.read(&object);

        if (value.canConvert<QObject*>()) {
            QObject *subObj = value.value<QObject*>();

            if (subObj) {
                jsonObject[name] = classToObject(*subObj);
            }
            else{
                LOG_WARNING(QString("%1 未初始化，已跳过。").arg(name));
            }
        }
        else {
            // 普通属性直接转换
            jsonObject[name] = QJsonValue::fromVariant(value);
        }
    }
    return jsonObject;
}

