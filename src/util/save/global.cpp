#include "global.h"

namespace Save {

Global::Global()
    : QObject() {}

QList<Tiny *> Global::tinySave() const {
    return m_tinySave;
}

void Global::setTinySave(const QList<Tiny *> &newTinySave) {
    if (m_tinySave == newTinySave)
        return;
    m_tinySave = newTinySave;
    emit tinySaveChanged();
}

} // namespace Save
