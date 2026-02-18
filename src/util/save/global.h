#ifndef SAVE_GLOBAL_H
#define SAVE_GLOBAL_H

#include "tiny.h"

#include <QObject>

namespace Save {

class Global : public QObject {
    Q_OBJECT

public:
    Q_PROPERTY(QList<Tiny *> tinySave READ tinySave WRITE setTinySave NOTIFY tinySaveChanged FINAL)

    static Global &instance();

    QList<Tiny *> tinySave() const;
    void setTinySave(const QList<Tiny *> &newTinySave);

private:
    Global();
    ~Global() = default;
    Global(const Global &) = delete;
    Global &operator=(const Global &) = delete;

    QList<Tiny *> m_tinySave;

signals:
    void tinySaveChanged();
};

inline Global &Global::instance() {
    static Global _instance;
    return _instance;
}

} // namespace Save

#endif // SAVE_GLOBAL_H
