#include "tiny.h"

namespace Save {

Tiny::Tiny(QObject *parent)
    : QObject{parent} {}

QString Tiny::name() const {
    return m_name;
}

void Tiny::setName(const QString &newName) {
    if (m_name == newName)
        return;
    m_name = newName;
    emit nameChanged();
}

QDateTime Tiny::dateTime() const {
    return m_dateTime;
}

void Tiny::setDateTime(const QDateTime &newDateTime) {
    if (m_dateTime == newDateTime)
        return;
    m_dateTime = newDateTime;
    emit dateTimeChanged();
}

quint64 Tiny::id() const {
    return m_id;
}

void Tiny::setId(quint64 newId) {
    if (m_id == newId)
        return;
    m_id = newId;
    emit idChanged();
}

} // namespace Save
