#include "jsonfileutil.h"
#include "fileutil.h"
#include "src/core/logger.h"
#include <QFileInfo>
#include <QMetaProperty>
#include <QSequentialIterable>
#include <QMetaType>
#include <QMetaSequence>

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

        QVariant propValue = object.property(key.toUtf8().constData());

        if (jsonValue.isArray()){
            QJsonArray jsonArray = jsonValue.toArray();

            if(propValue.canView<QSequentialIterable>() && (propValue.typeId() != qMetaTypeId<QString>()))
            {
                QSequentialIterable iterable = propValue.value<QSequentialIterable>();

                QVariantList subArray;
                for(const QVariant &i : iterable)
                {
                    subArray.append(i);
                }

                arrayToClass(subArray, jsonArray, propValue.metaType());

                propValue.setValue(subArray);

                if(!object.setProperty(key.toUtf8().constData(), propValue))
                    LOG_WARNING(QString("赋值失败，未找到对应转换器，类型名：%1 ").arg(key.toUtf8().constData()));
            }
            else
                LOG_WARNING(QString("%1 不是有效的数组对象，已跳过。").arg(key));
        }
        else if (jsonValue.isObject()) {
            // 获取当前 C++ 对象中对应的属性值（期望是一个 QObject*）
            if (propValue.canConvert<QObject*>()) {
                QObject* subObject = propValue.value<QObject*>();

                // 清理之前的数据
                if (subObject)
                    subObject->deleteLater();

                subObject = static_cast<QObject*>(propValue.metaType().create());

                if (subObject) {
                    QJsonObject jsonObject = jsonValue.toObject();
                    objectToClass(*subObject, jsonObject);
                    propValue.setValue(subObject);
                    if(!object.setProperty(key.toUtf8().constData(), propValue))
                        LOG_WARNING(QString("赋值失败，未找到对应转换器，类型名：%1 ").arg(key.toUtf8().constData()));
                } else {
                    LOG_WARNING(QString("无法创建类型对象: %1").arg(key));
                }
            }
            else
                LOG_WARNING(QString("%1 不是有效的类对象，已跳过。").arg(key));
        }
        else {
            // setProperty 会处理 int, bool, string, double 的转换
            if(!object.setProperty(key.toUtf8().constData(), jsonValue.toVariant()))
                LOG_WARNING(QString("赋值失败，未找到对应转换器，类型名：%1 ").arg(key.toUtf8().constData()));
        }
    }
}

void JsonFileUtil::arrayToClass(QVariantList &array, const QJsonArray &jsonArray, const QMetaType &listType)
{
    QString name = listType.name();
    QMetaType subType;

    if (name == "QVariantList"){
        subType = QMetaType::fromName("QVariant");
    }
    else if (name == "QStringList"){
        subType = QMetaType::fromName("QString");
    }
    else{
        // 3. 最后的保底：提取尖括号
        int pos = name.indexOf('<');
        int posBack = name.lastIndexOf('>');
        if (pos != -1 && posBack > pos)
            subType = QMetaType::fromName(name.mid(pos + 1, posBack - pos - 1).toUtf8());
        else{
            LOG_WARNING(QString("无法识别的类型 %1").arg(name));
        }
    }

    bool isPointer = subType.flags() & QMetaType::IsPointer;

    if(isPointer)
    {
        for(auto it = array.constBegin(); it != array.constEnd(); it ++)
        {
            if(it->canConvert<QObject*>())
                it->value<QObject*>()->deleteLater();
        }
    }

    array.clear();

    for(auto it = jsonArray.constBegin(); it != jsonArray.constEnd(); it ++){
        if(it->isArray())
        {
            QVariantList subArray;
            QJsonArray subJsonArray = it->toArray();
            arrayToClass(subArray, subJsonArray, subType);
            array.append(QVariant::fromValue(subArray));
        }
        else if(it->isObject())
        {
            if(isPointer && subType.isValid()){
                QObject* subObject = static_cast<QObject*>(subType.create());
                if(subObject){
                    QJsonObject subJsonObject = it->toObject();
                    objectToClass(*subObject, subJsonObject);
                    array.append(QVariant::fromValue(subObject));
                }
                else
                    LOG_WARNING(QString("无法创建数组元素类型: %1").arg(listType.name()));
            }
            else
                LOG_WARNING(QString("%1 不是有效的类对象，已跳过。").arg(listType.name()));
        }
        else
            array.append(QVariant::fromValue(it->toVariant()));
    }
}

QJsonObject JsonFileUtil::classToObject(QObject &object)
{
    QJsonObject jsonObject;
    const QMetaObject *metaObject = object.metaObject();

    for (int i = 0; i < metaObject->propertyCount(); i++) {
        QMetaProperty property = metaObject->property(i);

        QString name = QString::fromUtf8(property.name());

        // 舍弃 QT 自带的属性
        if (name == "objectName") continue;

        QVariant value = property.read(&object);

        if(value.canView<QSequentialIterable>() && value.typeId() != qMetaTypeId<QString>()){
            QVariantList subArray = value.toList();
            jsonObject[name] = classToArray(subArray);
        }
        else if (value.canConvert<QObject*>()) {
            QObject *subObject = value.value<QObject*>();

            if (subObject) {
                jsonObject[name] = classToObject(*subObject);
            }
            else{
                LOG_WARNING(QString("%1 未初始化，已跳过。").arg(name));
            }
        }
        else {
            jsonObject[name] = QJsonValue::fromVariant(value);
        }
    }
    return jsonObject;
}

QJsonArray JsonFileUtil::classToArray(QVariantList &array)
{
    QJsonArray jsonArray;

    if(array.isEmpty()) return jsonArray;

    bool isArray = array.first().canConvert<QVariantList>() && !array.first().canConvert<QString>();
    bool isPointer = array.first().metaType().flags() & QMetaType::IsPointer;
    bool canCoverQObject = array.first().canConvert<QObject*>();

    for(auto it = array.constBegin(); it != array.constEnd(); it ++){
        if(isArray){
            QVariantList subArray = it->toList();
            jsonArray.append(classToArray(subArray));
        }
        else if(isPointer){
            if (canCoverQObject) {
                QObject* subObject = it->value<QObject*>();
                if (subObject) {
                    jsonArray.append(classToObject(*subObject));
                } else {
                    LOG_WARNING(QString("数组中指针为空，写入 Null。"));
                    jsonArray.append(QJsonValue::Null);
                }
            } else
                LOG_WARNING(QString("数组元素无法转为 QObject*"));
        }
        else
        {
            jsonArray.append(QJsonValue::fromVariant(QVariant::fromValue(*it)));
        }
    }

    return jsonArray;
}
