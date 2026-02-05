#ifndef USER_H
#define USER_H

#include <QObject>

namespace Config {

class User : public QObject
{
    Q_OBJECT

public:
    static User &instance();

    Q_PROPERTY(QStringList fontFamilies MEMBER m_fontFamilies NOTIFY fontFamiliesChanged FINAL)
    Q_PROPERTY(quint16 fontSize MEMBER m_fontSize NOTIFY fontSizeChanged FINAL)
    Q_PROPERTY(quint16 fontWeight MEMBER m_fontWeight NOTIFY fontWeightChanged FINAL)
    Q_PROPERTY(qreal lineHight MEMBER m_lineHight NOTIFY lineHightChanged FINAL)

private:
    User();
    ~User() = default;
    User(const User&) = delete;
    User& operator= (const User&) = delete;

    QStringList m_fontFamilies = {"微软雅黑","Times New Roman"};
    quint16 m_fontSize = 16;
    quint16 m_fontWeight = 200;
    qreal m_lineHight = 2.0;

signals:
    void fontFamiliesChanged();
    void fontSizeChanged();
    void fontWeightChanged();
    void lineHightChanged();
};

} // namespace Config

#endif // USER_H
