#include "enumlist.h"

EnumList::EnumList() : QObject() {

};

EnumList &EnumList::instance() {
    static EnumList _instance;
    return _instance;
}
