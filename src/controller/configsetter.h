#ifndef CONFIGSETTER_H
#define CONFIGSETTER_H

#include <QObject>
#include <QSettings>
#include <QMutex>

class ConfigSetter : public QObject
{
    Q_OBJECT
public:
    static ConfigSetter *instance();
    void setSysValue(const QString &group, const QString &key, const QVariant &value);
    void setValue(const QString &group, const QString &key, const QVariant &value);
    QVariant sysValue(const QString& group, const QString& key, const QVariant& defaultValue = QVariant());
    QVariant value(const QString& group, const QString& key, const QVariant& defaultValue = QVariant());

signals:
    void valueChanged(const QString &group, const QString &key, const QVariant &value);

private:
    explicit ConfigSetter(QObject *parent = nullptr);
    void init();

private:
    static ConfigSetter *m_setter;
    QSettings *m_sysSettings;
    QSettings *m_userSettings;
    QMutex m_mutex;
};

#endif // CONFIGSETTER_H
