#ifndef WINDOWMANAGER_H
#define WINDOWMANAGER_H

#include "enumlist.h"

#include <QtQml>

class WindowManager : public QObject {
    Q_OBJECT

public:
    static WindowManager &instance();

    void init(QQmlApplicationEngine &engine);
    void deinit();
    bool isInitialized();

    Q_PROPERTY(EnumList::WindowType currentWindow READ currentWindow WRITE setCurrentWindow NOTIFY
                   currentWindowChanged FINAL)
    Q_PROPERTY(EnumList::WindowType lastWindow READ lastWindow WRITE setLastWindow NOTIFY
                   lastWindowChanged FINAL)

    EnumList::WindowType lastWindow() const;
    void setLastWindow(const EnumList::WindowType &newLastWindow);

    EnumList::WindowType currentWindow() const;
    void setCurrentWindow(const EnumList::WindowType &newCurrentWindow);

private:
    WindowManager();
    ~WindowManager() = default;
    WindowManager(const WindowManager &) = delete;
    WindowManager &operator=(const WindowManager &) = delete;

    bool m_isInitialized = false;

    EnumList::WindowType m_currentWindow = EnumList::WindowType::Uninit;
    EnumList::WindowType m_lastWindow = EnumList::WindowType::Uninit;

signals:
    void currentWindowChanged();
    void lastWindowChanged();
};

#endif // WINDOWMANAGER_H
