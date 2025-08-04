#ifndef SIGNALMANAGER_H
#define SIGNALMANAGER_H

//#include "data/datadef.h"
//#include "utils/grpc/gdefine.h"

#include <QObject>

#include "data/GlobalNetDataDef.h"
#include "data/global.h"
#include "tableinfo.h"
#include "controller/dbmanager.h"

namespace  MessageBoxManager{
enum MessageBoxType{
    Message_Tip = 0,
    Message_Warning,
    Message_Error
};
}

class SignalManager : public QObject
{
    Q_OBJECT
public:
    static SignalManager* instance();
signals:
    //登录信号
    void login(bool);
    void backHome();
    void updateSysTime();
    void updatePosInfo(GlobalData::EnumPosType,GlobalData::PosInfo);
    void boardCastAction(GlobalNetData::GatherMessage);
   // void initBoard(GlobalData::EnumPosType,QList<QList<Status::CircleState>>,QList<QList<QString>>);
    void dragBoxCircleStates(GlobalData::EnumPosType pos, Status::BoxCircleStates&);
    void dragTransferBoxCircleStates(GlobalData::EnumPosType exTransPos, Status::BoxCircleStates&);
    void clearBoard(GlobalData::EnumPosType);
    void updateTipBox(GlobalData::EnumPosType);
    void transferBorad(GlobalData::EnumPosType,GlobalData::EnumPosType,GlobalData::EnumPosType);
    void finishedThread(GlobalData::ThreadId,bool);
    void waitingWorkFlow(QString);
    void updateProcessItemState(int,int,Status::NodeState);
    void updateProcessItemName(int,int,QString);
    void reinitPrecessItemState(int);
    void updateProcessNode(GlobalData::ThreadId ,int);//更新流程节点
    void resetFinish(); //复位完成信号
    void updateFilterTime(ulong);
    void updateLockWithRunning(bool);
    void dropTipBox(GlobalData::EnumPosType);
    void dropToTansfer(GlobalData::EnumPosType);
    void updatePcrLabelStyle(QString, int, GlobalData::EnumPosType);
    void addConsumeTable(GlobalData::EnumPosType);
    void btnLoadingClicked();
    void btnUnlockDoorClicked();
    void extinguishAllBoardState();
    void updatePolygonBorderColor(GlobalData::EnumPosType,bool);
    void preHandleWorkFlow(int);
    void clearAirFlueValue();
    void sendToMonitor(const GlobalNetData::GatherMessage &);

    //pcr
    void stepChangeChecked(bool);
    void updateBackground(int pcrIndex, int index, int tmp);
    void stageChangeChecked(bool);
    void pcrReadOnly(bool);
    void updateStepGlobalIndex();
    void showPCRWidget(QString);

    //发起导出
    void handleExportData(const QMap<QString, WorkFlowTableData> &mapCheckedSchemes);
    //导出结束
    void finishedExportData(const QString &result);
    //发起导入
    void handleImportData(const QString &result);
    //导入进度
    void finishedImportData(Status::ParsingDataProcess, Status::ImportType);
    //重名信号
    void sendDuplicateName(const QString&, const QString&);
    //取消导入
    void cancelImport();
    //导入成功后更新页面
    void updateSchemeItems();

private:
    explicit SignalManager(QObject *parent = nullptr);
private:
    static SignalManager* m_signalManager;
};

#endif // SIGNALMANAGER_H
