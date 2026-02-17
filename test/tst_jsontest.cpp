#include <QtTest>
#include <QObject>
#include <./src/core/logger.h>
#include <./src/util/file/jsonfileutil.h>

class SingleClass : public QObject{
    Q_OBJECT

public:
    Q_PROPERTY(QStringList nameList READ nameList WRITE setNameList NOTIFY nameListChanged FINAL)
    Q_PROPERTY(quint16 name READ name WRITE setName NOTIFY nameChanged FINAL)
    Q_PROPERTY(QString fiak READ fiak WRITE setFiak NOTIFY fiakChanged FINAL)
    Q_PROPERTY(QList<quint16> nameNumberList READ nameNumberList WRITE setNameNumberList NOTIFY nameNumberListChanged FINAL)
    Q_PROPERTY(QList<QList<quint16>> time READ time WRITE setTime NOTIFY timeChanged FINAL)

    quint16 name() const;
    void setName(quint16 newName);
    QString fiak() const;
    void setFiak(const QString &newFiak);

    QStringList nameList() const;
    void setNameList(const QStringList &newNameList);

    QList<quint16> nameNumberList() const;
    void setNameNumberList(const QList<quint16> &newNameNumberList);

    QList<QList<quint16> > time() const;
    void setTime(const QList<QList<quint16> > &newTime);

signals:
    void nameChanged();
    void fiakChanged();

    void nameListChanged();

    void nameNumberListChanged();

    void timeChanged();

private:
    quint16 m_name = 1020;
    QString m_fiak = "fika";
    QStringList m_nameList = {};
    QList<quint16> m_nameNumberList;
    QList<QList<quint16> > m_time;
};

class PeakClass : public QObject{
    Q_OBJECT
public:

    Q_PROPERTY(SingleClass* single READ single WRITE setSingle NOTIFY singleChanged FINAL)
    Q_PROPERTY(QList<SingleClass*> single2 READ single2 WRITE setSingle2 NOTIFY single2Changed FINAL)

    SingleClass *single() const;
    void setSingle(SingleClass *newSingle);

    QList<SingleClass *> single2() const;
    void setSingle2(const QList<SingleClass *> &newSingle2);

signals:
    void singleChanged();

    void single2Changed();

private:
    SingleClass *m_single = nullptr;
    QList<SingleClass *> m_single2;
};

class JsonTest : public QObject {
    Q_OBJECT

private slots:
    // 测试开始前执行的操作
    void initTestCase() {
        auto& logger = Logger::instance();
        logger.initialize();
        logger.installQtMessageHandler();
        JsonFileUtil::registerListConverter<quint16>("QList<quint16>");
        JsonFileUtil::registerListConverter<QList<quint16>>("QList<QList<quint16>>");

    }

    // 每一个测试用例运行前执行
    void init() { /* 重置状态 */ }

    // 一个具体的测试用例
    void testSingleClass() {
        QFile jsonFile("./test/singleclass.json");

        SingleClass class1;
        class1.setFiak("noFiak");
        class1.setName(788);
        class1.setNameList({"788","887"});
        class1.setNameNumberList({123,312});
        class1.setTime({{1,2},{3,4}});
        SingleClass class2;
        JsonFileUtil::classToJson(jsonFile, class1);
        JsonFileUtil::jsonToClass(jsonFile, class2);

        QCOMPARE(class1.fiak(), class2.fiak());
        QCOMPARE(class1.name(), class2.name());
        QCOMPARE(class1.nameList(), class2.nameList());
        QCOMPARE(class1.nameNumberList(), class2.nameNumberList());
        QCOMPARE(class1.time(), class2.time());
    }

    void testPeakClass() {
        QFile jsonFile("./test/eakclass.json");

        PeakClass class1;
        class1.setSingle(new SingleClass());
        auto* class1_1 = class1.single();
        class1_1->setFiak("noFiak");
        class1_1->setName(788);
        class1_1->setNameList({"788","887"});
        class1_1->setNameNumberList({123,312});
        class1_1->setTime({{1,2},{3,4}});
        auto class1_2 = class1.single2();
        class1_2.append(class1_1);
        class1_2.append(class1_1);
        class1.setSingle2(class1_2);
        PeakClass class2;
        JsonFileUtil::classToJson(jsonFile, class1);
        JsonFileUtil::jsonToClass(jsonFile, class2);

        auto* class2_1 = class2.single();
        auto class2_2 = class2.single2();
        QCOMPARE(class1_1->fiak(), class2_1->fiak());
        QCOMPARE(class1_1->name(), class2_1->name());
        QCOMPARE(class1_1->nameList(), class2_1->nameList());
        QCOMPARE(class1_1->nameNumberList(), class2_1->nameNumberList());
        QCOMPARE(class1_1->time(), class2_1->time());
        QCOMPARE(class1_2[1]->nameNumberList(), class2_2[1]->nameNumberList());
    }

    // 测试结束后执行
    void cleanupTestCase() { /* 清理资源 */ }
};

// 生成 main 函数并运行测试
QTEST_MAIN(JsonTest)
#include "tst_jsontest.moc"

quint16 SingleClass::name() const
{
    return m_name;
}

void SingleClass::setName(quint16 newName)
{
    if (m_name == newName)
        return;
    m_name = newName;
    emit nameChanged();
}

QString SingleClass::fiak() const
{
    return m_fiak;
}

void SingleClass::setFiak(const QString &newFiak)
{
    if (m_fiak == newFiak)
        return;
    m_fiak = newFiak;
    emit fiakChanged();
}

QStringList SingleClass::nameList() const
{
    return m_nameList;
}

void SingleClass::setNameList(const QStringList &newNameList)
{
    if (m_nameList == newNameList)
        return;
    m_nameList = newNameList;
    emit nameListChanged();
}

QList<quint16> SingleClass::nameNumberList() const
{
    return m_nameNumberList;
}

void SingleClass::setNameNumberList(const QList<quint16> &newNameNumberList)
{
    if (m_nameNumberList == newNameNumberList)
        return;
    m_nameNumberList = newNameNumberList;
    emit nameNumberListChanged();
}

QList<QList<quint16> > SingleClass::time() const
{
    return m_time;
}

void SingleClass::setTime(const QList<QList<quint16> > &newTime)
{
    if (m_time == newTime)
        return;
    m_time = newTime;
    emit timeChanged();
}

SingleClass *PeakClass::single() const
{
    return m_single;
}

void PeakClass::setSingle(SingleClass *newSingle)
{
    if (m_single == newSingle)
        return;
    m_single = newSingle;
    emit singleChanged();
}

QList<SingleClass *> PeakClass::single2() const
{
    return m_single2;
}

void PeakClass::setSingle2(const QList<SingleClass *> &newSingle2)
{
    if (m_single2 == newSingle2)
        return;
    m_single2 = newSingle2;
    emit single2Changed();
}
