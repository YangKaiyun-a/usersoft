#include "mainwidget.h"
#include "qtimer.h"
#include "ui_mainwidget.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "hcscitoolkits/dialog/promptdialog.h"
#include "hcscitoolkits/dialog/faultinfodialog.h"
#include "data/define.h"
#include "application.h"
#include "utils/publicwidget.h"
#include "polygonwidget.h"
#include "data/global.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"
#include "view/heatsealwidget.h"
#include "view/heatpcrwidget.h"
#include "utils/mqttcommunication.h"
#include "log/db/logmng.h"
#include "view/loadconsumewidget.h"
#include "view/loadcavity3consumewidget.h"
#include "view/loadliteconsumewidget.h"
#include "consumetable.h"
#include "data/convertdatatoframe.h"
#include "tewlvewellreservior.h"
#include "data/parsemessageinfo.h"
#include "view/setschemesample.h"
#include "customcontrols/chamberwidget.h"
#include "customcontrols/processmonitorwidget.h"

#include <QApplication>
#include <QBitmap>
#include <QScreen>
#include <QStyle>
#include <QFile>
#include <QFileDialog>
#include <QStandardPaths>
#include <settings/settingswidget.h>
#include <ui/logswidget.h>
#include <ultraviolet/ultravioletsettingdialog.h>


using namespace GlobalData;

const QColor STATE_DASH_COLOR = QColor(54,144,144);//虚线边框颜色

MainWidget::MainWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainWidget)
{
    ui->setupUi(this);
    init();
}

bool MainWidget::isExperimentRunning()
{
    return isExperimentRunning(m_workFlow1);
}

bool MainWidget::isExperimentRunning(MainWidget::WorkFlowInformation info)
{
    if(info.expState == Exp_Running)
        return true;
    else
        return false;
}

int MainWidget::getWorkFlowId()
{
//    if(m_workFlow1.expState == Exp_unInit || m_workFlow1.expState == Exp_Stop || m_workFlow1.expState == Exp_Finish)
//        return  FirstExperiment;
//    else
//        return  SecondExperiment;

    return  FirstExperiment;
}

MainWidget::~MainWidget()
{
    delete ui;
}

void MainWidget::init()
{
    initCarrierInfo();
    initCavityWidget();
    initDoorMode();
    startSystemDateTime();
    initWidget();
    initProcess();
    initFirstWorkFlowTime();
    initStateWidget();
    initConnect();
    initCompanyInfo();
}

void MainWidget::initCarrierInfo()
{
    QString jsonPath;
    m_machineType  = hApp->m_setter->sysValue("machine","type").toString();
    if(m_machineType == GL01)
        jsonPath = ":/carrierJson/gl01.json";
    else if(m_machineType == GL_Lite)
    {
        jsonPath = ":/carrierJson/gl_lite.json";
        ui->btnUltraviolet->hide();
    }

    m_chamberItems = JsonDataAnalyzer::instance()->parseCarrierTableJson(jsonPath);
}

void MainWidget::initCavityWidget()
{
    showCavityWidget();
    if(m_chamberItems.size() == 1)
    {
        //获取屏幕大小
        QScreen *primaryScreen = QGuiApplication::primaryScreen();
        //获取主屏幕的分辨率
        QSize screenSize = primaryScreen->size();
        m_mapChamberWidget.value(Chamber::Cavity1)->setFixedSize(screenSize.width() * 0.58, screenSize.height() * 0.75);
    }
    if(m_chamberItems.size() == 3)
    {
        QLayout *Layout = ui->mainContentWiget->layout();
        QHBoxLayout* mainContenLayout = qobject_cast<QHBoxLayout*>(Layout);
        mainContenLayout->setStretch(0,19);
        mainContenLayout->setStretch(1,4);
        mainContenLayout->setStretch(2,8);
    }
    showWarning(false);
}

void MainWidget::initWidget()
{
    m_schemeWgt = new SetSchemeSample();
    ui->mainStackWidget->addWidget(m_schemeWgt);

    m_settings = new SettingsWidget();
    ui->mainStackWidget->addWidget(m_settings);

    m_logWidget = new LogsWidget();
    ui->mainStackWidget->addWidget(m_logWidget);
}

void MainWidget::initStateWidget()
{
    QPen pen;
    pen.setBrush(QBrush(STATE_DASH_COLOR));//设置笔刷
    //设置虚线间隔
    QVector<qreal> dashes;
    qreal space = 2;
    dashes << 4 << space << 12 <<space;
    pen.setDashPattern(dashes);
    pen.setWidth(1);
    ui->StateLegendWidget->setPen(pen);
}

void MainWidget::showCavityWidget()
{
    QLayout *Layout = ui->mainContentWiget->layout();
    QHBoxLayout* mainContenLayout = qobject_cast<QHBoxLayout*>(Layout);

    for(const ChamberItem &chamberItem : m_chamberItems)
    {
        ChamberWidget* cWt = new ChamberWidget(chamberItem);
        mainContenLayout->addWidget(cWt);
        if(chamberItem.chamberName.contains("chamer 1"))
        {
            m_vecChamber1Pos = cWt->getChamberPosVector();
            m_mapChamberWidget.insert(Chamber::Cavity1,cWt);
            cWt->addBtnLoading();
            cWt->addBtnUnlockDoor();
            cWt->hideBtnUnlockDoor();
        }
        else if(chamberItem.chamberName.contains("chamer 2"))
        {
            m_vecChamber2Pos = cWt->getChamberPosVector();
            m_mapChamberWidget.insert(Chamber::Cavity2,cWt);
        }
        else if(chamberItem.chamberName.contains("chamer 3"))
        {
            m_vecChamber3Pos = cWt->getChamberPosVector();
            m_mapChamberWidget.insert(Chamber::Cavity3,cWt);
            cWt->addBtnUnlockDoor();
            cWt->hideBtnUnlockDoor();
        }
    }
}

void MainWidget::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::waitingWorkFlow,this,&MainWidget::onWaitingWorkFlow);
    connect(hApp->m_sigmanager,&SignalManager::backHome,this,[=](){
        ui->mainStackWidget->setCurrentIndex(0);
    });
    connect(this,&MainWidget::showLoadConsumeOption,this,&MainWidget::onShowLoadConsumeOption);
    connect(m_schemeWgt,&SetSchemeSample::confirm,this,&MainWidget::onConfirmScheme);
    connect(hApp->m_sigmanager,&SignalManager::updateSysTime,this,&MainWidget::onUpdateTime);
    connect(hApp->m_sigmanager,&SignalManager::finishedThread,this,&MainWidget::onFinishThread);
    connect(&MqttCommunication::instance(),&MqttCommunication::faultInfoReveived,this,&MainWidget::onHandleFaultInfo);
    connect(&MqttCommunication::instance(),&MqttCommunication::senserStateChanged,this,&MainWidget::onSenserStateChanged);
    connect(&MqttCommunication::instance(),&MqttCommunication::machineStateChanged,this,&MainWidget::onMachineStateChanged);
    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        ui->btnOperator->setText(dOPERATORMNG->accountName());
    });
    connect(hApp->m_sigmanager,&SignalManager::updateLockWithRunning,this,&MainWidget::onUpdateLockWithRunning);
    connect(hApp->m_sigmanager,&SignalManager::btnLoadingClicked,this,&MainWidget::onBtnLoadingClicked);
    connect(hApp->m_sigmanager,&SignalManager::btnUnlockDoorClicked,this,&MainWidget::onBtnUnlockDoorClicked);
    connect(m_schemeWgt, &SetSchemeSample::backHome, this, [=](){
        ui->mainStackWidget->setCurrentIndex(0);
    });
    connect(hApp->m_sigmanager, &SignalManager::preHandleWorkFlow, this, &MainWidget::onPreHandleWorkFlow);
    connect(ui->labprocess1, &WorFlowNameWidget::workflowNameClicked, this, &MainWidget::onWorkflowNameClicked);
}

void MainWidget::initCompanyInfo()
{
    QString company = hApp->m_setter->sysValue("company","name").toString();
    ui->labJianghan->hide();
    if(company == HCSCI)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
        ui->labLogo->setAlignment(Qt::AlignCenter);
    }
    else if(company == JIANGHAN)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
        ui->labLogo->setAlignment(Qt::AlignCenter);
        ui->labJianghan->show();
    }
}

void MainWidget::startSystemDateTime()
{
    //开启定时器更新系统时间
    QTimer *timer = new QTimer(this);
    //为了实现两个时间用同一个定时器
    connect(timer,&QTimer::timeout,hApp->m_sigmanager,&SignalManager::updateSysTime);
    timer->start(1000);
}

void MainWidget::onSenserStateChanged(GlobalNetData::SensorState sensor)
{
    if(sensor.chamber1DoorState.chamber == 1)
        gSensorState.chamber1DoorState.state = sensor.chamber1DoorState.state;
    else if(sensor.chamber3DoorState.chamber == 3)
        gSensorState.chamber3DoorState.state = sensor.chamber3DoorState.state;
}

void MainWidget::onHandleFaultInfo(GlobalNetData::AlarmMessage info)
{
    handleWorkFlowFault(info);
}

void MainWidget::onMachineStateChanged(GlobalNetData::MachineState state)
{
    setExpState1(ConvertDataToFrame::connvertToExtState(state.state));
}

void MainWidget::onUpdateTime()
{
    QDateTime curdatetime = QDateTime::currentDateTime();
    ui->labTime->setText(curdatetime.toString("hh:mm:ss"));
    ui->labDate->setText(curdatetime.toString("yyyy/MM/dd"));
}

/*-----------------------------------------------------------------
* @函数名称         updateTable
* @创建时间         2023-04-13
* @创建人           shuwenzhi
* @函数说明         更新台面每个位置的耗材状态
* @输入参数         无
* @输出参数         无
* @返回值           无
------------------------------------------------------------------*/
void MainWidget::updateTable(int cavity)
{
    if(cavity == 1)
    {
        for(auto p : m_vecChamber1Pos)
        {
            Q_EMIT hApp->m_sigmanager->addConsumeTable(static_cast<GlobalData::EnumPosType>(p));
        }
    }
    else if(cavity == 3)
    {
        for(auto p : m_vecChamber3Pos)
        {
            Q_EMIT hApp->m_sigmanager->addConsumeTable(static_cast<GlobalData::EnumPosType>(p));
        }
    }
}

bool MainWidget::isShouldCloseDoor()
{
    if(isLockWithRunning)
    {
        if(gSensorState.chamber1DoorState.state || gSensorState.chamber3DoorState.state)
            return true;
        else
            return false;
    }
    else
        return false;

}

void MainWidget::getCurrentRunningTime()
{
    if(!m_startDateTime.isValid())
        return;

    //获取当前时间作为结束时间
    QDateTime endDateTime = QDateTime::currentDateTime();
    qDebug() << "实验结束时间：" << endDateTime;

    //计算 结束-开始 的秒数差
    int seconds = m_startDateTime.secsTo(endDateTime);
    Q_EMIT hApp->m_sigmanager->updateFilterTime(seconds);

}

/*-----------------------------------------------------------------
* @函数名称         onShowLoadConsumeOption
* @创建时间         2023-01-16
* @创建人           shuwenzhi
* @函数说明         判断进入此页面时，是否需要提示用户选择方案
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void MainWidget::onShowLoadConsumeOption()
{
    if(Exp_unInit == expState1())
    {
        OptionDialog option;
        option.setOkMessage("选择方案");
        option.setMsg("当前实验未选择实验方案，请选择！");
        if(QDialog::Accepted == option.exec())
            onBtnLoadingClicked();
    }
}

void MainWidget::onConfirmScheme(ConfigUI configUI, WorkflowSysParam workflowSysparam)
{
    handleWorkflowSysParam(workflowSysparam);
    //方案更新后的重新初始化界面
    if(FirstExperiment == getWorkFlowId())
    {
        m_workFlow1.config = configUI;
        m_workFlow1.actNode = -1;//正在执行节点
        m_workFlow1.controlSec = 0;//记录流程1定时器响应次数，用于实现节点闪烁
        m_workFlow1.expState = Exp_unInit;//流程运行状态
        m_workFlow1.currRunningCavity = Chamber::NonCavity;
        updateProcessItemBaseOnSysParam(FirstExperiment);
    }

    //获取台面信息
    ConsumeTable::getInstance().setTableWorkFlowName(configUI);
    //装载页面
    ui->mainStackWidget->setCurrentIndex(0);
    if(m_machineType == GL01)
    {
        loadGL01();
    }
    else
    {
        loadLite();
    }

    m_isOperatorPause = false;
}

void MainWidget::onUpdateLargeTubeOriginVisible()
{
    if(nullptr == m_largeTubeOriginWidget) return;
    if(m_largeTubeOriginWidget->isHidden())
        m_largeTubeOriginWidget->show();
    else
        m_largeTubeOriginWidget->hide();
}

void MainWidget::onFinishThread(ThreadId id, bool b)
{
    Q_UNUSED(b);
    //流程结束后将当前节点置为结束状态
    if(id == FirstExperiment)
    {
//        if(!isExperimentRunning())
//        {
//            MqttCommunication::instance().unsubscribeToTopic(MACHINE_ACTION_NODE);
//            m_isSubscribeActionNode = false;
//        }
//        ui->firstProcessWidget->setFinishRange(0,m_workFlow1.actNode); //widget序号从0开始

//        //流程完毕后自动导出pcr数据
//        exportPcrTemperature();

//        MessageDialog msg("流程已结束，请取走产物");
//        msg.exec();
//        //打开所有腔室防风罩

//        //显示装载按钮
//        m_mapChamberWidget.value(Chamber::Cavity1)->showBtnLoading();


    }
    return;
}

void MainWidget::loadGL01(bool prevState)
{
    LoadConsumeWidget consumeWgt(m_workflowSysParam);

    if(prevState)
    {
        consumeWgt.setPrevState();
    }

    consumeWgt.setFixedSize(m_mapChamberWidget.value(Chamber::Cavity1)->width() + m_mapChamberWidget.value(Chamber::Cavity2)->width(), m_mapChamberWidget.value(Chamber::Cavity1)->height());
    if(QDialog::Accepted == consumeWgt.exec())
    {
        updateTable(1);
        if(!m_workflowSysParam.table3NavagationName.isEmpty())
        {
            LoadCavity3ConsumeWidget consumeCavity3Wgt(m_workflowSysParam);
            consumeCavity3Wgt.setFixedSize(m_mapChamberWidget.value(Chamber::Cavity3)->width() * 2, m_mapChamberWidget.value(Chamber::Cavity1)->height());
            if(QDialog::Rejected == consumeCavity3Wgt.exec())
            {
                loadGL01(true);
            }
            else
            {
                updateTable(3);
                if(FirstExperiment == getWorkFlowId())
                {
                    setExpState1(Exp_Init);
                }

                //更新剩余时间
                showFirstWorkFlowRemainingTime();
                //清空运行时间
                clearFirstWorkFlowRunningTime();
                //显示流程名称
                ui->labprocess1->setText(m_workflowSysParam.sub_c_name);

                PromptDialog pdg;
                pdg.exec();
            }
        }
    }
    else
    {
        onBtnLoadingClicked();
    }
}

void MainWidget::loadLite()
{
    LoadLiteConsumeWidget consumeWgt(m_workflowSysParam);

    consumeWgt.setFixedSize(m_mapChamberWidget.value(Chamber::Cavity1)->width() + 500, m_mapChamberWidget.value(Chamber::Cavity1)->height() + 50);
    if(QDialog::Accepted == consumeWgt.exec())
    {
        updateTable(1);
        setExpState1(Exp_Init);
        //更新剩余时间
        showFirstWorkFlowRemainingTime();
        //清空运行时间
        clearFirstWorkFlowRunningTime();
        //显示流程名称
        ui->labprocess1->setText(m_workflowSysParam.sub_c_name);

        PromptDialog pdg;
        pdg.exec();
    }
    else
    {
        onBtnLoadingClicked();
    }
}

void MainWidget::isLockChamberDoor(bool option)
{
    if(option)
    {
        if(isLockWithRunning)
        {
            qDebug() << "锁住腔室门";
            QString str8 = QString("{\"control\":0, \"module_id\": 4,\"module\": \"门锁\",\"index\":\"\"}");
            MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str8.toUtf8());
            QString str9 = QString("{\"control\":0, \"module_id\": 27,\"module\": \"门锁\",\"index\":\"\"}");
            MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str9.toUtf8());
        }
    }
    else
    {
        qDebug() << "解锁腔室门";
        QString str4 = QString("{\"control\":1, \"module_id\": 4,\"module\": \"门锁\",\"index\":\"\"}");
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str4.toUtf8());
        QString str5 = QString("{\"control\":1, \"module_id\": 27,\"module\": \"门锁\",\"index\":\"\"}");
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str5.toUtf8());
    }
}

void MainWidget::isInactiveBeep(bool option)
{
    if(option)
    {
        if(m_isBeepActive)
        {
            qDebug() << "关闭蜂鸣器";
            QString str6 = QString("{\"control\":0, \"module_id\": 32,\"module\": \"外设\",\"index\":\"\"}");
            MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str6.toUtf8());
            m_isBeepActive = false;
        }
    }
    else
    {
        if(!m_isBeepActive)
        {
            qDebug() << "激活蜂鸣器";
            QString str1 = QString("{\"control\":1, \"module_id\": 32,\"module\": \"外设\",\"index\":\"\"}");
            MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str1.toUtf8());
            m_isBeepActive = true;
            QTimer::singleShot(5000, this, [=](){
                isInactiveBeep(true);
            });
        }
    }
}

void MainWidget::openAllWindShield()
{
    qDebug() << "打开所有冷存位盖子";
    // 开腔室1核酸冷存位盖子
    QString str1 = QString("{\"control\":1, \"module_id\": 3,\"module\": \"核酸冷存\",\"index\":\"\"}");
    MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str1.toUtf8());
    // 开腔室1原始管冷存位盖子
    QString str2 = QString("{\"control\":1, \"module_id\": 2,\"module\": \"原始管冷存\",\"index\":\"\"}");
    MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str2.toUtf8());
    // 开腔室3文库冷存位盖子
    QString str3 = QString("{\"control\":1, \"module_id\": 23,\"module\": \"文库冷存\",\"index\":\"\"}");
    MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str3.toUtf8());
}

void MainWidget::onWorkflowNameClicked()
{
    if(!m_monitor || !m_monitor->isHidden())
    {
        return;
    }

    m_monitor->show();
}

void MainWidget::onWaitingWorkFlow(QString msg)
{
    qDebug() << "进入流程暂停节点，即将暂停";

    m_isOperatorPause = true;

    m_waitingMessage = msg;
    //开起蜂鸣器(5s后自动关闭)
    isInactiveBeep(false);
    //开腔室1核酸冷存位盖子
    QString str3 = QString("{\"control\":1, \"module_id\": 3,\"module\": \"核酸冷存\",\"index\":\"\"}");
    MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str3.toUtf8());
    //解锁腔室门
    isLockChamberDoor(false);
    //弹窗提示
    showWaitingDialog();
    //关闭蜂鸣器
    isInactiveBeep(true);
    m_waitingMessage.clear();
}

void MainWidget::initProcess()
{
    //初始化开始停止按钮样式
    QPixmap pix(":/res/images/start.png");
    ui->btnStartorPause1->setMask(QBitmap(pix.mask()));
    ui->btnStartorPause1->setProperty("state",true);
    CHANGE_BORDER(ui->btnStartorPause1);
    ui->btnStop1->setMask(QBitmap(pix.mask()));
    ui->btnStop1->setProperty("state",true);
    ui->btnStartorPause1->setEnabled(false);
    ui->btnStop1->setEnabled(false);

    //初始化流程1
    QStringList processNames;
    processNames << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";
    ui->firstProcessWidget->setStepText(processNames);
    QHBoxLayout* hboxLayout1 = new QHBoxLayout();
    for (int i =0;i<processNames.size();i++)
    {
        ProcessStepItem* item = new ProcessStepItem(GlobalData::FirstExperiment,i,processNames.at(i));
        hboxLayout1->addWidget(item);
    }
    hboxLayout1->setContentsMargins(0,0,0,0);
    hboxLayout1->setSpacing(0);
    ui->firstProcessWidget->setLayout(hboxLayout1);

    connect(hApp->m_sigmanager,&SignalManager::updateProcessNode,this,&MainWidget::onUpdateProcessItem);

    m_workFlow1.controlSec= 0;

    if(!m_monitor)
    {
        m_monitor = new ProcessMonitorWidget(this);
    }

    m_monitor->setWindowTitle("消息控制台");
    m_monitor->hide();
    connect(hApp->m_sigmanager, &SignalManager::sendToMonitor, m_monitor, &ProcessMonitorWidget::receiveMessage);

    //设置QSS属性
    ui->firstProcess->setProperty("Active",false);
    CHANGE_BORDER(ui->firstProcess);
}

void MainWidget::on_btnExit_clicked()
{
    if(isExperimentRunning())
    {
        MessageDialog msg("实验正在运行，请先停止实验！");
        msg.exec();
        return;
    }
    ui->mainStackWidget->setCurrentIndex(0);
    Q_EMIT hApp->m_sigmanager->login(false);
}


void MainWidget::on_btnStartorPause1_clicked()
{
    if(Exp_Running == m_workFlow1.expState)
    {
        qDebug() << "即将暂停实验1";
        MqttCommunication::instance().publishMessage(WORKFLOW_CONTROL_PAUSE,QString::number(FirstExperiment).toUtf8());
        showWaitingDialog();
    }else if(Exp_Pause == m_workFlow1.expState)
    {
        //若之前状态为人工加入节点，则进行如下操作
        if(m_isOperatorPause)
        {
            //关腔室1核酸冷存位盖子
            QString str7 = QString("{\"control\":0, \"module_id\": 3,\"module\": \"核酸冷存\",\"index\":\"\"}");
            MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MODULE, str7.toUtf8());
            //锁住腔室门
            isLockChamberDoor(true);

            m_isOperatorPause = false;
        }

        if(isShouldCloseDoor())
        {
            MessageDialog msg("请关闭腔室门后，再开始实验！");
            msg.exec();
            return;
        }
        qDebug() << "即将继续实验1";
        //锁腔室门(运行时锁止)
        isLockChamberDoor(true);
        MqttCommunication::instance().publishMessage(WORKFLOW_CONTROL_RESUME,QString::number(FirstExperiment).toUtf8());
    }else
    {
        if(isShouldCloseDoor())
        {
            MessageDialog msg("请关闭腔室门后，再开始实验！");
            msg.exec();
            return;
        }
        qDebug() << "即将开始实验1";
        //锁腔室门(运行时锁止)
        isLockChamberDoor(true);
        if(!m_isSubscribeActionNode)
        {
            qDebug() << "订阅节点消息和设备状态";
            MqttCommunication::instance().subscribeToTopic(MACHINE_ACTION_NODE);
            MqttCommunication::instance().subscribeToTopic(MACHINE_REPORT_STATUS);
            m_isSubscribeActionNode = true;
        }
        WorkFlowTableData config = DBManager::instance()->getWorkflowConfigBySubCName(m_workFlow1.config.workFlowName);
        QString execStr = ParseInstance.createExecuteStr(FirstExperiment,config);
        MqttCommunication::instance().publishMessage(EXECUTIVE_SCHEME,execStr.toUtf8());
    }
}

void MainWidget::on_btnStop1_clicked()
{
    OptionDialog option("流程未运行完成，停止后不再执行后续动作，是否确定停止？");
    option.setOkMessage("确定");
    option.setCancelMessage("取消");
    if(QDialog::Rejected == option.exec())
        return;
    qDebug() << "即将结束实验1";
    MqttCommunication::instance().publishMessage(WORKFLOW_CONTROL_STOP,QString::number(FirstExperiment).toUtf8());
    showWaitingDialog();
}

Chamber::Cavity MainWidget::currRunningCavity(int threadID) const
{
    Q_UNUSED(threadID);
    return m_workFlow1.currRunningCavity;
}

ExpStatus MainWidget::expState1() const
{
    return m_workFlow1.expState;
}

void MainWidget::setExpState1(ExpStatus newExpState1)
{
    if(m_workFlow1.expState == newExpState1)
        return;

    m_preWorkFlow.expState = m_workFlow1.expState;
    m_workFlow1.expState = newExpState1;
    qDebug() << "状态改变为:" << newExpState1;

    switch (newExpState1) {
    case Exp_unInit:
        ui->btnStartorPause1->setEnabled(false);
        ui->btnStop1->setEnabled(false);
        break;
    case Exp_Init:
        ui->btnStartorPause1->setEnabled(true);
        break;
    case Exp_Running:
        handleWorkFlowRunning();
        break;
    case Exp_Pause:
        handleWorkFlowPause();
        break;
    case Exp_Stop:
        handleWorkFlowStop();
        break;
    case Exp_Finish:
        handleWorkFlowFinish();
        break;
    case Exp_Fault:
        handleWorkFlowFaultWithoutInfo();
        break;
    }
    CHANGE_BORDER(ui->btnStartorPause1);
}

/*-----------------------------------------------------------------
* @函数名称         onUpdateProcessItem
* @创建时间         2022/03/07
* @创建人           shuwenzhi
* @函数说明         id 线程id node 当前节点
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void MainWidget::onUpdateProcessItem(GlobalData::ThreadId id, int node)
{
    qDebug() << "ThreadID" << id << "ActNode" << node;
    if(id == FirstExperiment)
    {
        if(node != m_workFlow1.actNode)
        {
            //更新节点状态
            if(-1 != m_workFlow1.actNode)
            {
                Q_EMIT hApp->m_sigmanager->updateProcessItemState(id,m_workFlow1.actNode,Status::Node_Finish);
                ui->firstProcessWidget->setFinishRange(0,m_workFlow1.actNode); //widget序号从0开始
            }
            m_workFlow1.actNode = node;
        }
    }
    //若为第一个节点，则设为运行
    Q_EMIT hApp->m_sigmanager->updateProcessItemState(id,node,Status::Node_Running);
    return;
}

void MainWidget::onBtnLoadingClicked()
{
    ui->mainStackWidget->setCurrentWidget(m_schemeWgt);
}

void MainWidget::on_btnSetting_clicked()
{
    ui->mainStackWidget->setCurrentWidget(m_settings);
    m_settings->setInitialWidget();
}

void MainWidget::on_btnRecord_clicked()
{
    ui->mainStackWidget->setCurrentWidget(m_logWidget);
    m_logWidget->EnterDlgBefore();
}

void MainWidget::on_btnUltraviolet_clicked()
{
    UltravioletSettingDialog dlg;
    dlg.exec();
}

void MainWidget::showWarning(bool isShow)
{
    if(isShow)
        ui->btnWarning->show();
    else
        ui->btnWarning->hide();
}

void MainWidget::exportPcrTemperature()
{
    if(!DBManager::instance()->exportPcrTemperature())
    {
        MessageDialog msg("导出PCR温度数据失败！");
        msg.exec();
    }
}

void MainWidget::stopAllState()
{
    GlobalData::PosInfo posInfo;
    posInfo.boardState = Status::Lengend_Finish;

    qDebug() << "熄灭所有图标";
    Q_EMIT hApp->m_sigmanager->extinguishAllBoardState();

}

void MainWidget::initFirstWorkFlowTime()
{
    //仅初始化
    initRunningTimer();
    initRemainingTimer();
}

void MainWidget::initRunningTimer()
{
    m_runningTimer1 = new QTimer(this);
    m_elapsedTime1 = QTime(0, 0, 0);
    connect(m_runningTimer1, &QTimer::timeout, this, &MainWidget::onUpdateFirstWorkFlowRunningTime);
}

void MainWidget::initRemainingTimer()
{
    m_remainingTimer1 = new QTimer(this);
    m_remainingTime1 = QTime(0, 0, 0);
    connect(m_remainingTimer1, &QTimer::timeout, this, &MainWidget::onUpdateFirstWorkFlowRemainingTime);
}

void MainWidget::showFirstWorkFlowRemainingTime()
{
    QString str = "剩余运行时间：" + m_workflowSysParam.flowRunningTime;
    ui->labRemaindTotalTime1->setText(str);
    m_remainingTime1 = QTime::fromString(m_workflowSysParam.flowRunningTime, "hh:mm:ss");
}

void MainWidget::clearAllFirstWorkTime()
{
    clearFirstWorkFlowRunningTime();
    clearFirstWorkFlowRemainingTime();
}

void MainWidget::clearFirstWorkFlowRunningTime()
{
    if(m_runningTimer1)
    {
        m_runningTimer1->stop();
        m_elapsedTime1 = QTime(0, 0, 0);
        ui->labRunningTotalTime1->setText("已经运行时间：00:00:00");
    }
}

void MainWidget::clearFirstWorkFlowRemainingTime()
{
    if(m_remainingTimer1)
    {
        m_remainingTimer1->stop();
        m_remainingTime1 = QTime::fromString(m_workflowSysParam.flowRunningTime, "hh:mm:ss");
        ui->labRemaindTotalTime1->setText("剩余运行时间：00:00:00");
    }
}

void MainWidget::onUpdateFirstWorkFlowRunningTime()
{
    m_elapsedTime1 = m_elapsedTime1.addSecs(1);
    QString elapsedTimeString = "已经运行时间：" + m_elapsedTime1.toString("hh:mm:ss"); 
    ui->labRunningTotalTime1->setText(elapsedTimeString);

}

void MainWidget::onUpdateFirstWorkFlowRemainingTime()
{
    m_remainingTime1 = m_remainingTime1.addSecs(-1);
    QString remainingTimeString = "剩余运行时间：" + m_remainingTime1.toString("hh:mm:ss");
    ui->labRemaindTotalTime1->setText(remainingTimeString);
}

void MainWidget::onBtnUnlockDoorClicked()
{
    isLockChamberDoor(false);
    //点击后隐藏按钮
    m_mapChamberWidget.value(Chamber::Cavity1)->hideBtnUnlockDoor();
}

void MainWidget::onUpdateLockWithRunning(bool isCheck)
{
    if(isCheck)
        isLockWithRunning = true;
    else
        isLockWithRunning = false;
}

void MainWidget::handleWorkflowSysParam(WorkflowSysParam workflowSysParam)
{
    m_workflowSysParam = workflowSysParam;
}

void MainWidget::updateProcessItemBaseOnSysParam(int workFlowIndex)
{
    clearProcessWidget(workFlowIndex);
    reInitProcessWidget(workFlowIndex);
}

void MainWidget::clearProcessWidget(int workFlowIndex)
{
    if(workFlowIndex == FirstExperiment)
    {
        QLayout* layout = ui->firstProcessWidget->layout();
        QLayoutItem* item;
        while((item = layout->takeAt(0)) != nullptr)
        {
            if(item->widget())
                delete item->widget();
        }
        delete item;
    }
}

void MainWidget::reInitProcessWidget(int workFlowIndex)
{
    QStringList processNames;
    int newSize = m_workflowSysParam.processNames.size();
    m_processLastNode = newSize - 1;
    if(workFlowIndex == FirstExperiment)
    {
        for(int i = 0; i < newSize; i++)
        {
            processNames << m_workflowSysParam.processNames.at(i);
        }

        ui->firstProcessWidget->setStepText(processNames);

        for (int i =0;i<processNames.size();i++)
        {
            ProcessStepItem* item = new ProcessStepItem(GlobalData::FirstExperiment,i,processNames.at(i));
            ui->firstProcessWidget->layout()->addWidget(item);
        }
        ConvertDataToFrame::initFlowNodes(processNames);
        ui->firstProcessWidget->setStepCount(processNames.size());
        ui->firstProcessWidget->reFresh();
        ui->firstProcessWidget->setActiveRange(0,m_processLastNode);
        Q_EMIT hApp->m_sigmanager->reinitPrecessItemState(FirstExperiment);
    }
}

void MainWidget::showResetDiglog()
{
    m_resetDialog = new MessageDialog("正在进行流程预备动作，请稍候！");
    m_resetDialog->setAttribute(Qt::WA_DeleteOnClose);
    m_resetDialog->setConfirmText("");
    m_resetDialog->showSpinner();
    m_resetDialog->setBtnEnable(false);
    m_resetDialog->exec();
    m_resetDialog = nullptr;
}

void MainWidget::updateResetDialog()
{
    if(m_resetDialog)
    {
        m_resetDialog->hideSpinner();
        m_resetDialog->setConfirmText("确定");
        m_resetDialog->setBtnEnable(true);
        m_resetDialog->setMsg("流程已开始！");
    }
}

void MainWidget::initDoorMode()
{
    SysParamConfiguration config  = DBManager::instance()->getSysParam();
    if(config.doorState.openDoorMode == 0)
        isLockWithRunning = false;
    else
        isLockWithRunning = true;
}

void MainWidget::initPressureLabel(QLabel *labPressure, QWidget* widget)
{
    QLayout *Layout = widget->layout();
    QHBoxLayout* currentLayout = qobject_cast<QHBoxLayout*>(Layout);
    QHBoxLayout *hLayout = new QHBoxLayout();
    if(currentLayout)
    {
        QLabel *lab = new QLabel("压力：");
        hLayout->addWidget(lab);
        hLayout->addWidget(labPressure);
        currentLayout->addLayout(hLayout);
    }
}

void MainWidget::initVentilationLabel(QLabel *labVentilationRate, QWidget *widget)
{
    QLayout *Layout = widget->layout();
    QHBoxLayout* currentLayout = qobject_cast<QHBoxLayout*>(Layout);
    QHBoxLayout *hLayout = new QHBoxLayout();
    if(currentLayout)
    {
        QLabel *lab = new QLabel("换气次数：");
        currentLayout->addWidget(lab);
        currentLayout->addWidget(labVentilationRate);
        currentLayout->addLayout(hLayout);
    }
}

void MainWidget::showAllBtnUnlockDoor()
{
    m_mapChamberWidget.value(Chamber::Cavity1)->showBtnUnlockDoor();
}

void MainWidget::hideAllBtnUnlockDoor()
{
    m_mapChamberWidget.value(Chamber::Cavity1)->hideBtnUnlockDoor();
}

void MainWidget::handleWorkFlowFinish()
{
    //清空剩余时间
    clearFirstWorkFlowRemainingTime();
    //暂停运行时间
    m_runningTimer1->stop();
    //清空所有图标
    stopAllState();
    //更新圆形大节点
    Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment,m_workFlow1.actNode,Status::Node_Finish);
    ui->firstProcessWidget->setFinishRange(0,m_workFlow1.actNode);
    //断开动作节点订阅
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_ACTION_NODE);
    //断开设备状态订阅
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_REPORT_STATUS);
    m_isSubscribeActionNode = false;
    //流程完毕后自动导出pcr数据
    exportPcrTemperature();
    //更新过滤器使用时长
    getCurrentRunningTime();
    //开起蜂鸣器(5s后自动关闭)
    isInactiveBeep(false);
    //弹窗提示
    MessageDialog msg("流程已结束，请取走产物");
    msg.exec();
    //关闭蜂鸣器
    isInactiveBeep(true);
    //解锁腔室门
    isLockChamberDoor(false);
    //打开所有腔室防风罩
    openAllWindShield();
    //显示装载按钮
    m_mapChamberWidget.value(Chamber::Cavity1)->showBtnLoading();
    //解禁注销按钮
    ui->btnExit->setEnabled(true);
    //解禁紫外按钮
    ui->btnUltraviolet->setEnabled(true);
    //更改运行按钮
    ui->btnStartorPause1->setProperty("state", true);
    ui->btnStartorPause1->setEnabled(false);
    ui->btnStop1->setEnabled(false);
    //保存操作日志
    dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"实验完成",QString("线程号：%1").arg(FirstExperiment));
}

void MainWidget::handleWorkFlowStop()
{
    //熄灭所有图标
    stopAllState();
    //暂停运行时间
    m_runningTimer1->stop();
    //暂停剩余时间
    m_remainingTimer1->stop();
    //清空风道和换气次数
    Q_EMIT hApp->m_sigmanager->clearAirFlueValue();
    //更新圆形大节点
    Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment,m_workFlow1.actNode,Status::Node_Terminatino);
    //断开动作节点订阅、设备状态订阅
    qDebug() << "取消订阅节点消息和设备状态";
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_ACTION_NODE);
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_REPORT_STATUS);
    m_isSubscribeActionNode = false;
    //更新过滤器使用时长
    getCurrentRunningTime();
    //弹窗提示
    updateWaitingDialog();
    //流程完毕后自动导出pcr数据
    exportPcrTemperature();
    //解锁腔室门
    isLockChamberDoor(false);
    //打开所有腔室防风罩
    openAllWindShield();
    //显示装载按钮
    m_mapChamberWidget.value(Chamber::Cavity1)->showBtnLoading();
    //解禁注销按钮
    ui->btnExit->setEnabled(true);
    //更改运行按钮
    ui->btnStartorPause1->setProperty("state", true);
    ui->btnStartorPause1->setEnabled(false);
    ui->btnStop1->setEnabled(false);
    //解禁紫外按钮
    ui->btnUltraviolet->setEnabled(true);
    //保存操作日志
    dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"停止实验",QString("线程号：%1").arg(FirstExperiment));
}

void MainWidget::handleWorkFlowPause()
{
    //更改运行按钮
    ui->btnStartorPause1->setProperty("state", true);
    //显示暂停成功弹窗
    updateWaitingDialog();
    //暂停剩余时间
    m_remainingTimer1->stop();
    //更新圆形大节点
    Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment,m_workFlow1.actNode,Status::Node_Pause);
    //显示所有解锁按钮
    showAllBtnUnlockDoor();
    //保存操作日志
    dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"暂停实验",QString("线程号：%1").arg(FirstExperiment));
}

void MainWidget::handleWorkFlowRunning()
{
    //继续/开始流程剩余时间
    m_remainingTimer1->start(1000);
    //隐藏所有解锁按钮
    hideAllBtnUnlockDoor();
    //禁止点击注销按钮
    ui->btnExit->setEnabled(false);
    //禁止点击紫外按钮
    ui->btnUltraviolet->setEnabled(false);
    //更改运行按钮
    ui->btnStartorPause1->setProperty("state", false);
    ui->btnStop1->setEnabled(true);
    //继续运行
    if(m_preWorkFlow.expState == Exp_Pause)
    {
        //更新圆形大节点
        Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment,m_workFlow1.actNode,Status::Node_Running);
        //保存操作日志
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"继续实验",QString("线程号：%1").arg(FirstExperiment));

    }
    else if(m_preWorkFlow.expState == Exp_Init)
    {
        //将圆形节点激活
        for (int i = AN_BOND; i<m_processLastNode+1; i++)
            Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment, i, Status::Node_Active);

        //隐藏装载按钮
        m_mapChamberWidget.value(Chamber::Cavity1)->hideBtnLoading();
        //开始计时流程运行时间
        m_runningTimer1->start(1000);
        //清空上次实验时间并记录实验开始时间
        m_startDateTime = QDateTime();
        m_startDateTime = QDateTime::currentDateTime();
        qDebug() << "实验开始时间：" << m_startDateTime;
        //保存实验记录
        dLOGMNG->saveTestLog(dOPERATORMNG->accountName(),QString("%1").arg(m_workFlow1.config.flux),m_workFlow1.config.workFlowName);
        //保存操作日志
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"开始实验",QString("线程号：%1").arg(FirstExperiment));
    }
}

void MainWidget::handleWorkFlowFault(GlobalNetData::AlarmMessage info)
{
    //暂停流程倒计时
    m_runningTimer1->stop();
    //暂停剩余时间
    m_remainingTimer1->stop();
    //熄灭所有图标
    stopAllState();
    //更新过滤器使用时长
    getCurrentRunningTime();
    //断开动作节点订阅
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_ACTION_NODE);
    //断开设备状态订阅
    MqttCommunication::instance().unsubscribeToTopic(MACHINE_REPORT_STATUS);
    m_isSubscribeActionNode = false;
    //打开所有腔室防风罩
    isLockChamberDoor(false);
    //解禁注销按钮
    ui->btnExit->setEnabled(true);
    //若超过限制级
    if(info.level > Alarm_Error)
    {
        //停止圆形大节点
        Q_EMIT hApp->m_sigmanager->updateProcessItemState(FirstExperiment, m_workFlow1.actNode, Status::Node_Terminatino);
        //更改运行按钮
        ui->btnStartorPause1->setProperty("state", true);
        ui->btnStartorPause1->setEnabled(false);
        ui->btnStop1->setEnabled(false);
    }
    CHANGE_BORDER(ui->btnStartorPause1);
    //保存日至
    dLOGMNG->saveErrorLog(info.detail, info.code, PublicWidget::getFaultLevelText(info.level));
    //开起蜂鸣器(5s后自动关闭)
    isInactiveBeep(false);
    //弹窗提示
    FaultInfoDialog msg(info);
    connect(&msg, &FaultInfoDialog::sendOption, [=] (AlarmHandleResponse response) {
        //将处理方案发送给中位机
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_ALERT_OPTION, QString::number(response.hanle).toUtf8());
    });
    msg.exec();
    //关闭蜂鸣器
    isInactiveBeep(true);
}

void MainWidget::handleWorkFlowFaultWithoutInfo()
{
    //解禁注销按钮
    ui->btnExit->setEnabled(true);
    showWarning(true);
}

void MainWidget::showWaitingDialog()
{
    m_waitingDialog = new MessageDialog("正在结束当前动作，请稍候！");
    m_waitingDialog->setAttribute(Qt::WA_DeleteOnClose);
    m_waitingDialog->setConfirmText("");
    m_waitingDialog->showSpinner();
    m_waitingDialog->setBtnEnable(false);
    m_waitingDialog->exec();
    m_waitingDialog = nullptr;
}

void MainWidget::updateWaitingDialog()
{
    if(!m_waitingDialog)
        return;
    m_waitingDialog->hideSpinner();
    m_waitingDialog->setConfirmText("确定");
    m_waitingDialog->setBtnEnable(true);

    if(m_workFlow1.expState == Exp_Pause)
        m_waitingDialog->setMsg("设备已暂停运动!\n" + m_waitingMessage);
    else if(m_workFlow1.expState == Exp_Stop)
        m_waitingDialog->setMsg("流程已结束，请取走产物!");
}

void MainWidget::onPreHandleWorkFlow(int state)
{
    if(state == 0)
        showResetDiglog();
    else if(state == 1)
        updateResetDialog();
}
