#ifndef SAVE_TINY_H
#define SAVE_TINY_H

#include <QDateTime>
#include <QObject>

namespace Save {

class Tiny : public QObject {
    Q_OBJECT
public:
    Tiny(QObject *parent = nullptr);

    Q_PROPERTY(quint64 id READ id WRITE setId NOTIFY idChanged FINAL)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged FINAL)
    Q_PROPERTY(QDateTime dateTime READ dateTime WRITE setDateTime NOTIFY dateTimeChanged FINAL)

    QString name() const;
    void setName(const QString &newName);

    QDateTime dateTime() const;
    void setDateTime(const QDateTime &newDateTime);

    quint64 id() const;
    void setId(quint64 newId);

signals:
    void nameChanged();
    void dateTimeChanged();
    void idChanged();

private:
    QString m_name;
    QDateTime m_dateTime;
    quint64 m_id;
};

} // namespace Save

#endif // SAVE_TINY_H
