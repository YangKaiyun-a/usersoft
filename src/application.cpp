#include "application.h"
#include "controller/dbmanager.h"
#include "controller/jsondataanalyzer.h"
#include "qdir.h"
#include "utils/mqttcommunication.h"
#include "data/convertdatatoframe.h"
#include "account/db/accountmng.h"
#include "log/db/logmng.h"

#include <logmanager.h>
#include <QThread>

Application* Application::m_singlenApplication = nullptr;

Application::Application(int &argc, char **argv)
    : QApplication(argc,argv)
{
    init();
}

Application *Application::instance()
{
    return m_singlenApplication;
}

Application *Application::instance(int &argc, char **argv)
{
    if(m_singlenApplication == nullptr)
    {
        m_singlenApplication = new Application(argc,argv);
    }
    return m_singlenApplication;
}

void Application::init()
{
    //创建用户目录
    QDir dir(QApplication::applicationDirPath() + "/hcsci");
    if(!dir.exists())
        dir.mkdir(QApplication::applicationDirPath() + "/hcsci");

    LogManager::getInstance(); //初始化日志
    m_setter = ConfigSetter::instance();
    m_sigmanager = SignalManager::instance();
}

bool Application::initInstance()
{
    //初始化数据库
    m_dbManager = DBManager::instance();
    QThread* thread = new QThread();
    m_dbManager->moveToThread(thread);

    bool isConnected = m_dbManager->connectDataBase();
    if(!isConnected)
        return false;

    //初始化用户数据库
    dOPERATORMNG->initDataBase();
    //初始化日志数据库
    dLOGMNG->initDataBase();

    ConvertDataToFrame::initData();
    MqttCommunication::instance();
    initJsonDataThread();

    return true;
}

void Application::initJsonDataThread()
{
    qRegisterMetaType<WorkFlowTableData>("WorkFlowTableData");
    qRegisterMetaType<QMap<QString, WorkFlowTableData>>("QMap<QString, WorkFlowTableData>");

    JsonDataAnalyzer *jsonAnalyzer = JsonDataAnalyzer::instance();
    QThread* jsonThread = new QThread();
    jsonAnalyzer->moveToThread(jsonThread);

    connect(jsonThread, &QThread::started, jsonAnalyzer, &JsonDataAnalyzer::onOpenDataBase);
    connect(jsonThread, &QThread::finished, jsonAnalyzer, &JsonDataAnalyzer::onCloseDataBase);

    jsonThread->start();
}

void Application::registerTypes()
{
    qRegisterMetaType<GlobalNetData::GatherMessage>("GlobalNetData::GatherMessage");
    qRegisterMetaType<SysParamConfiguration>("SysParamConfiguration");
}
