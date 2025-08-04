#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include "data/global.h"
#include "view/setschemesample.h"
#include "GlobalNetDataDef.h"
#include "hcscitoolkits/circlelabelbox.h"
#include "hcscitoolkits/processstepitem.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/hspinner.h"
#include "table/tableinfo.h"
#include "customcontrols/chamberwidget.h"
#include "customcontrols/processmonitorwidget.h"

namespace Ui {
class MainWidget;
}

class polygonWidget;
class SetSchemeSample;
class SettingsWidget;
class LogsWidget;

using namespace WorkFlow;
class MainWidget : public QWidget
{
    Q_OBJECT

    struct WorkFlowInformation{
        int actNode = -1;//正在执行节点
        int controlSec;//记录流程1定时器响应次数，用于实现节点闪烁
        ExpStatus expState = Exp_unInit;//流程运行状态
        Chamber::Cavity currRunningCavity =Chamber::NonCavity;
        ConfigUI config;//方案的UI信息
    };
public:
    explicit MainWidget(QWidget *parent = nullptr);
    bool isExperimentRunning();
    bool isExperimentRunning(WorkFlowInformation info);
    int getWorkFlowId();
    ~MainWidget();
    ExpStatus expState1() const;
    void setExpState1(ExpStatus newExpState1);
    Chamber::Cavity currRunningCavity(int threadID) const;
    void showWarning(bool isShow);
    void exportPcrTemperature();
    void stopAllState();

signals:
    void updateFilmCount(int);
    void showLoadConsumeOption();
    void PickScheme();

private:
    void init();
    void initWidget();
    void initProcess();
    void initStateWidget();
    void initConnect();
    void initCompanyInfo();
    void initFirstWorkFlowTime();
    void initRunningTimer();
    void initRemainingTimer();
    void initDoorMode();
    void initCavityWidget();
    void initPressureLabel(QLabel* labPressure, QWidget* widget);
    void initVentilationLabel(QLabel* labVentilationRate, QWidget* widget);
    void initCarrierInfo();

    void showCavityWidget();
    void startSystemDateTime();
    void showFirstWorkFlowRemainingTime();
    void clearAllFirstWorkTime();
    void clearFirstWorkFlowRunningTime();
    void clearFirstWorkFlowRemainingTime();
    void showAllBtnUnlockDoor();
    void hideAllBtnUnlockDoor();

    void updateTable(int cavity);
    bool isShouldCloseDoor();
    void handleWorkflowSysParam(WorkflowSysParam workflowSysParam);
    void updateProcessItemBaseOnSysParam(int workFlowIndex);
    void clearProcessWidget(int workFlowIndex);
    void reInitProcessWidget(int workFlowIndex);
    void showResetDiglog();
    void updateResetDialog();
    void handleWorkFlowFinish();
    void handleWorkFlowStop();
    void handleWorkFlowPause();
    void handleWorkFlowRunning();
    void handleWorkFlowFault(GlobalNetData::AlarmMessage info);
    void handleWorkFlowFaultWithoutInfo();
    void showWaitingDialog();
    void updateWaitingDialog();
    void getCurrentRunningTime();
    void loadGL01(bool prevState = false);
    void loadLite();
    void isLockChamberDoor(bool option);
    void isInactiveBeep(bool option);
    void openAllWindShield();

private slots:
    void onWorkflowNameClicked();
    void onSenserStateChanged(GlobalNetData::SensorState sensor);
    void onHandleFaultInfo(GlobalNetData::AlarmMessage info);
    void onMachineStateChanged(GlobalNetData::MachineState state);
    void onUpdateTime();
    void onShowLoadConsumeOption();
    void onConfirmScheme(ConfigUI, WorkflowSysParam);
    void onUpdateProcessItem(GlobalData::ThreadId id, int node);
    void onUpdateLargeTubeOriginVisible();
    void onFinishThread(GlobalData::ThreadId,bool);
    void onUpdateFirstWorkFlowRunningTime();
    void onUpdateFirstWorkFlowRemainingTime();
    void onWaitingWorkFlow(QString msg);
    void onUpdateLockWithRunning(bool);
    void onBtnLoadingClicked();
    void onBtnUnlockDoorClicked();
    void onPreHandleWorkFlow(int);
    void on_btnExit_clicked();

    void on_btnStartorPause1_clicked();

    void on_btnStop1_clicked();

    void on_btnSetting_clicked();

    void on_btnRecord_clicked();

    void on_btnUltraviolet_clicked();

private:
    Ui::MainWidget *ui;
    WorkFlowInformation m_preWorkFlow;
    WorkFlowInformation m_workFlow1;

    polygonWidget* m_largeTubeOriginWidget = nullptr;
    bool m_isSubscribeActionNode = false;
    QVector<int> m_vecChamber1Pos;
    QVector<int> m_vecChamber2Pos;
    QVector<int> m_vecChamber3Pos;

    SetSchemeSample* m_schemeWgt = nullptr;
    SettingsWidget* m_settings = nullptr;
    LogsWidget* m_logWidget = nullptr;

    int m_usingTime = 0;
    QDateTime m_startDateTime;
    bool m_isExpRunning = false;

    QTimer* m_runningTimer1 = nullptr;       //计时流程1运行时间
    QTimer* m_remainingTimer1 = nullptr;     //流程1倒计时
    QTime m_elapsedTime1;
    QTime m_remainingTime1;

    bool isLockWithRunning = true;
    WorkflowSysParam m_workflowSysParam;
    Status::BoxCircleStates m_BoxCircleStates;
    int m_processLastNode;
    MessageDialog *m_resetDialog = nullptr;
    ChamberItems m_chamberItems;
    QMap<Chamber::Cavity, ChamberWidget*> m_mapChamberWidget;   //存储腔室指针
    MessageDialog* m_waitingDialog = nullptr;
    QString m_machineType;
    QString m_waitingMessage;
    bool m_isBeepActive = false;

    ProcessMonitorWidget *m_monitor = nullptr;
    bool m_isOperatorPause = false;
};

#endif // MAINWIDGET_H
