#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <QObject>
#include "normal.h"
#include "tiny.h"

namespace Save {

class Manager : public QObject {
    Q_OBJECT

public:
    static Manager &instance();

    Normal *lordSave(quint64 id);
    QList<Tiny *> lordTinySave();
    quint64 saveSave(QString name);

private:
    Manager();
    ~Manager() = default;
    Manager(const Manager &) = delete;
    Manager &operator=(const Manager &) = delete;

signals:
};

inline Manager &Manager::instance() {
    static Manager _instance;
    return _instance;
}

} // namespace Save

#endif // SAVE_MANAGER_H
