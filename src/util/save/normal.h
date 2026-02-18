#ifndef SAVE_NORMAL_H
#define SAVE_NORMAL_H

#include <QObject>

namespace Save {

class Normal : public QObject {
    Q_OBJECT
public:
    explicit Normal(QObject *parent = nullptr);

signals:
};

} // namespace Save

#endif // SAVE_NORMAL_H
