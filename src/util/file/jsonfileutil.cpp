#include "jsonfileutil.h"
#include "fileutil.h"
#include "src/core/logger.h"
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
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

bool JsonFileUtil::ojectToJson(QFile &file, QObject &object)
{
    QJsonObject jsonObject;
    const QMetaObject *metaObject = object.metaObject();

    for (int i = 0; i < metaObject->propertyCount(); i++) {
        QMetaProperty property = metaObject->property(i);
        QString name = QString::fromUtf8(property.name());
        //舍弃 QT 自带的属性
        if (name == "objectName") continue;
        QVariant value = property.read(&object);
        jsonObject[name] = QJsonValue::fromVariant(value);
    }
    QJsonDocument jsonDocument(jsonObject);
    return writeJsonDocument(file, jsonDocument);
}

bool JsonFileUtil::jsonToObject(QFile &file, QObject &object)
{
    QJsonDocument jsonDocument;
    if(!readJsonDocument(file, jsonDocument)) return false;

    const QJsonObject jsonObject = jsonDocument.object();

    for (auto it = jsonObject.begin(); it != jsonObject.end(); it++) {
        QString key = it.key();
        QVariant value = it.value().toVariant();

        // setProperty 会自动处理类型转换
        object.setProperty(key.toUtf8().constData(), value);
    }

    return true;
}

