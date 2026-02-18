#include "windowmanager.h"

WindowManager::WindowManager()
    : QObject() {};

WindowManager &WindowManager::instance() {
    static WindowManager _instance;
    return _instance;
}

void WindowManager::init(QQmlApplicationEngine &engine) {
    engine.rootContext()->setContextProperty("WindowManager", &WindowManager::instance());
}

void WindowManager::deinit() {
    m_isInitialized = false;
}

bool WindowManager::isInitialized() {
    return m_isInitialized;
}

EnumList::WindowType WindowManager::lastWindow() const {
    return m_lastWindow;
}

void WindowManager::setLastWindow(const EnumList::WindowType &newLastWindow) {
    if (m_lastWindow == newLastWindow)
        return;
    m_lastWindow = newLastWindow;
    emit lastWindowChanged();
}

EnumList::WindowType WindowManager::currentWindow() const {
    return m_currentWindow;
}

void WindowManager::setCurrentWindow(const EnumList::WindowType &newCurrentWindow) {
    if (m_currentWindow == newCurrentWindow)
        return;
    m_currentWindow = newCurrentWindow;
    emit currentWindowChanged();
}
