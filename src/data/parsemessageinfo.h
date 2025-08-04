#ifndef PARSEMESSAGEINFO_H
#define PARSEMESSAGEINFO_H

#include <QMap>
#include <QObject>

#include "GlobalNetDataDef.h"
#include "global.h"
#include "dbmanager.h"

#define ParseInstance ParseMessageInfo::instance()

class ParseMessageInfo : public QObject
{
    Q_OBJECT
public:
    static ParseMessageInfo& instance();

    explicit ParseMessageInfo(QObject *parent = nullptr);
    /*************解析MQtt数据****************************************/
    ///解析actionNode
    GlobalNetData::GatherMessage parseActionNode(const QString& data);
    GlobalNetData::AlarmMessage parseFaultInfo(const QString& json);
    GlobalNetData::SensorState parseSensorState(const QString& jsonString);
    GlobalNetData::MachineState parseMachineState(const QString& json);
    GlobalNetData::ProcessBarState parseProcessBarState(const QString &json);
    GlobalNetData::CheckPrepareResult parseCheckPrepare(const QString &json);
    GlobalNetData::TipStackStatus parseTipStack(const QString &json);
    GlobalNetData::ResetStatus parseReportResult(const QString &json);
    GlobalNetData::PCRTemperatureStatus parsePCRResult(const QString &json);
    GlobalNetData::AirFlueData jsonToChamberData(const QString& jsonString);
    QString createExecuteStr(int id,const WorkFlowTableData& config);
    QString createUVControlStr(int control,int chambers);
    void handleAction(GlobalNetData::GatherMessage msg);
    void handleMagnenticReset();
    void isUpdatePolygonBorderColor(bool option);
    void handleClawGrabDeliverOnStart();    //处理夹爪放置start
    void handleClawGrabDeliverOnFinish();   //处理夹爪放置finish
    void handleClawGrabAquireOnStart();     //处理夹爪抓取start
    void handleClawGrabAquireOnFinish();    //处理夹爪抓取finish
    void handleSquirt();             //处理喷液

    /*************解析系统参数****************************************/
signals:
private:
    GlobalNetData::GatherMessage m_preMsg;
    QMap<int,GlobalNetData::GatherMessage> m_cachePosInfo1; //流程1已经开始的动作
    QMap<int,GlobalNetData::GatherMessage> m_cachePosInfo2; //流程1已经开始的动作
    GlobalData::EnumPosType m_clawGrab = GlobalData::PT_NOT_DEFINE; //记录夹爪中夹取的位置
    GlobalData::EnumPosType m_clawGrabInTransfer = GlobalData::PT_NOT_DEFINE; //记录放置到第几个转运位
    GlobalData::EnumPosType m_heatSharkPos = GlobalData::PT_NOT_DEFINE; //记录加热振荡位放置的耗材板位
    GlobalData::EnumPosType m_sharkPos =GlobalData::PT_NOT_DEFINE; //记录振荡模块放置上放置的耗材板位
    GlobalData::EnumPosType m_heatFilmPos = GlobalData::PT_NOT_DEFINE;//记录热封模块上存放的板位
    GlobalData::EnumPosType m_pcr1Pos = GlobalData::PT_NOT_DEFINE;
    GlobalData::EnumPosType m_pcr2Pos = GlobalData::PT_NOT_DEFINE;
};

#endif // PARSEMESSAGEINFO_H
