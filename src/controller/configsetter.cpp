#include "configsetter.h"

#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QApplication>
#include <QTextCodec>

ConfigSetter *ConfigSetter::m_setter = nullptr;



ConfigSetter::ConfigSetter(QObject *parent) : QObject(parent)
{
    init();
}

void ConfigSetter::init()
{
    m_sysSettings = new QSettings(QApplication::applicationDirPath() + "/conf/sys.ini", QSettings::IniFormat, this);
    m_userSettings = new QSettings(QApplication::applicationDirPath() + "/hcsci/user.ini", QSettings::IniFormat, this);

    m_sysSettings->setIniCodec(QTextCodec::codecForName("UTF-8"));
}


ConfigSetter *ConfigSetter::instance()
{
    if (!m_setter)
    {
        m_setter = new ConfigSetter();
    }

    return m_setter;
}

void ConfigSetter::setSysValue(const QString& group, const QString& key, const QVariant& value)
{
    QMutexLocker locker(&m_mutex);

    m_sysSettings->beginGroup(group);
    m_sysSettings->setValue(key, value);
    m_sysSettings->endGroup();
}

void ConfigSetter::setValue(const QString &group, const QString &key, const QVariant &value)
{
    QMutexLocker locker(&m_mutex);

    m_userSettings->beginGroup(group);
    m_userSettings->setValue(key, value);
    m_userSettings->endGroup();

    emit valueChanged(group, key, value);
}

QVariant ConfigSetter::sysValue(const QString &group, const QString &key, const QVariant &defaultValue)
{
    QMutexLocker locker(&m_mutex);

    QVariant value;
    m_sysSettings->beginGroup(group);
    value = m_sysSettings->value(key, defaultValue);
    m_sysSettings->endGroup();

    return value;
}

QVariant ConfigSetter::value(const QString& group, const QString& key, const QVariant& defaultValue)
{
    QMutexLocker locker(&m_mutex);

    QVariant value;
    m_userSettings->beginGroup(group);
    value = m_userSettings->value(key, defaultValue);
    m_userSettings->endGroup();

    return value;
}
