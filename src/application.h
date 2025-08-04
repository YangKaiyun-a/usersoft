#ifndef APPLICATION_H
#define APPLICATION_H

#include <QObject>
#include <QApplication>

#include "configsetter.h"
#include "signalmanager.h"
#include "dbmanager.h"

#include <QThread>

#define hApp (static_cast<Application *>(Application::instance()))


Q_DECLARE_METATYPE(GlobalNetData::GatherMessage)
Q_DECLARE_METATYPE(SysParamConfiguration)


class Application : public QApplication
{
    Q_OBJECT

public:
    static Application* instance();
    static Application* instance(int &argc, char **argv);
    void init();
    bool initInstance();
    void registerTypes();//注册类型
    explicit Application(int &argc, char **argv);
    void initJsonDataThread();

public:
    ConfigSetter* m_setter = nullptr;
    SignalManager* m_sigmanager= nullptr;
    DBManager* m_dbManager= nullptr;
    QString m_LoginName= nullptr;

private:
    void initSettings();

private:
    static Application* m_singlenApplication;
    QThread * m_pMqttCommunication;
};

#endif // APPLICATION_H
