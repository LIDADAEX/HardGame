#include "user.h"

namespace Config {

User::User()
    : QObject() {}

User &User::instance() {
    static User _instance;
    return _instance;
}
} // namespace Config
