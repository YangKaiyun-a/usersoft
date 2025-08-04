#include "parsemessageinfo.h"
#include "convertdatatoframe.h"
#include "application.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

using namespace GlobalData;

QStringList g_actionNames;

ParseMessageInfo& ParseMessageInfo::instance()
{
    static ParseMessageInfo instance;
    return instance;
}

ParseMessageInfo::ParseMessageInfo(QObject *parent)
    : QObject{parent}
{

}

/*-----------------------------------------------------------------
* @函数名称         parseActionNode
* @创建时间         2023-01-04
* @创建人           shuwenzhi
* @函数说明         解析执行动作返回的信息，并转换为U能识别的结构
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
GlobalNetData::GatherMessage ParseMessageInfo::parseActionNode(const QString &data)
{
    GlobalNetData::GatherMessage msg;
    QJsonDocument loadDoc = QJsonDocument::fromJson(data.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("actionName"))
        {
            msg.actionName = json["actionName"].toString();
            msg.actionId = ConvertDataToFrame::convertToActionEnum(msg.actionName);
        }
        if(json.contains("actuator"))
        {
            msg.actuator = json["actuator"].toString();
        }
        if(json.contains("tableId"))
        {
            msg.tableId = json["tableId"].toInt();
        }
        if(json.contains("flowId"))
        {
            msg.flowId = json["flowId"].toInt();
        }
        if(json.contains("actionState"))
        {
            msg.state = static_cast<GlobalNetData::GatherMessage::actionState>(json["actionState"].toInt());
        }
        if(json.contains("tipType"))
        {
            msg.tipType = json["tipType"].toString();
        }
        if(json.contains("storage"))
        {
            msg.storage = json["storage"].toString();
        }
        if(json.contains("holeIndex"))
        {
            msg.holeIndex = json["holeIndex"].toInt();
        }
        if(json.contains("quantity"))
        {
            msg.quantity = json["quantity"].toInt();
        }
        if(json.contains("stage_message"))
        {
            msg.stageMessage = json["stage_message"].toString();
        }
        if(json.contains("node_message"))
        {
            msg.node_message = json["node_message"].toString();
        }
        if(json.contains("module_id"))
        {
            msg.module_id = json["module_id"].toInt();
        }
        if(json.contains("scheme_name"))
        {
            msg.scheme_name = json["scheme_name"].toString();
        }
    }
    //由于中位机发送结束信息，仅有动作名称和结束指令，因此需要缓存
    if(GlobalNetData::GatherMessage::START == msg.state)
    {
        if(FirstExperiment == msg.flowId)
        {
            m_cachePosInfo1[msg.actionId] = msg;
        }
        else
        {
            m_cachePosInfo2[msg.actionId] = msg;
        }
        m_preMsg = msg;
    }
    else if(GlobalNetData::GatherMessage::FINISH == msg.state)
    {
        if(FirstExperiment == msg.flowId)
        {
            if(m_cachePosInfo1.contains(msg.actionId))
            {
                m_preMsg = m_cachePosInfo1[msg.actionId];
                m_preMsg.state = msg.state;
                m_cachePosInfo1.remove(msg.actionId);
            }else
            {
                qDebug() << "未找到" << msg.actionName << "的开始状态";
                return msg;
            }
        }else
        {
            if(m_cachePosInfo2.contains(msg.actionId))
            {
                m_preMsg = m_cachePosInfo2[msg.actionId];
                m_preMsg.state = msg.state;
                m_cachePosInfo2.remove(msg.actionId);
            }else
            {
                //部分动作只有结束状态没有开始状态
                qDebug("error ActionId");
                return msg;
            }
        }
    }
    handleAction(msg);

    //发送给控制台用于显示
    if(msg.state == 0)
    {
        Q_EMIT hApp->m_sigmanager->sendToMonitor(msg);
    }

    return msg;
}

GlobalNetData::AlarmMessage ParseMessageInfo::parseFaultInfo(const QString &json)
{
    GlobalNetData::AlarmMessage result;

    QJsonDocument loadDoc = QJsonDocument::fromJson(json.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("dateTime"))
        {
            result.dateTime = json["dateTime"].toString();
        }
        if(json.contains("code"))
        {
            result.code = json["code"].toString();
        }
        if(json.contains("schemeName"))
        {
            result.schemeName = json["schemeName"].toString();
        }
        if(json.contains("level"))
        {
            result.level = static_cast<GlobalNetData::AlarmLevel>(json["level"].toInt());
        }
        if(json.contains("module"))
        {
            result.module = json["module"].toString();
        }
        if(json.contains("detail"))
        {
            result.detail = json["detail"].toString();
        }
        if(json.contains("repair"))
        {
            result.repair = json["repair"].toString();
        }
        if(json.contains("flowId"))
        {
            result.flowId = json["flowId"].toInt();
        }
        if(json.contains("info"))
        {
            result.info = json["info"].toString();
        }
        if(json.contains("table"))
        {
            result.table = json["table"].toInt();
        }
    }
    return result;
}

GlobalNetData::SensorState ParseMessageInfo::parseSensorState(const QString &jsonString)
{
    GlobalNetData::SensorState sensorState;

    // 将JSON字符串转换为QJsonDocument
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonString.toUtf8());
    if(jsonDoc.isObject())
    {
        QJsonObject json = jsonDoc.object();
        if(json.contains("chamber"))
        {
            if(json["chamber"].toInt() == 1)
            {
                sensorState.chamber1DoorState.chamber = json["chamber"].toInt();
                sensorState.chamber1DoorState.state = json["state"].toInt();
            }
            else if(json["chamber"].toInt() == 3)
            {
                sensorState.chamber3DoorState.chamber = json["chamber"].toInt();
                sensorState.chamber3DoorState.state = json["state"].toInt();
            }
        }

    }
    return sensorState;
}

GlobalNetData::MachineState ParseMessageInfo::parseMachineState(const QString& json)
{
    GlobalNetData::MachineState machineState;
    QJsonDocument loadDoc = QJsonDocument::fromJson(json.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("state"))
        {
            machineState.state = static_cast<GlobalNetData::machine_state>(json["state"].toInt());
        }
    }
    return machineState;
}

GlobalNetData::ProcessBarState ParseMessageInfo::parseProcessBarState(const QString &json)
{
    GlobalNetData::ProcessBarState barState;
    QJsonDocument loadDoc = QJsonDocument::fromJson(json.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("total"))
        {
            barState.total = json["total"].toInt();
        }
        if(json.contains("chamber"))
        {
            barState.chamber = json["chamber"].toInt();
        }
        if(json.contains("module"))
        {
            barState.module = ConvertDataToFrame::translateToCN(json["module"].toString());
        }
        if(json.contains("state"))
        {
            barState.state = json["state"].toInt();
        }
        if(json.contains("result"))
        {
            barState.result = json["result"].toInt();
        }
    }
    return barState;
}

GlobalNetData::CheckPrepareResult ParseMessageInfo::parseCheckPrepare(const QString &jsonString)
{
    GlobalNetData::CheckPrepareResult result;

    // 解析 JSON
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8());
    QJsonObject obj = doc.object();

    // 解析 chambers 数组
    QJsonArray chambersArray = obj["chambers"].toArray();
    for (const auto& chamberItem : chambersArray) {
        QJsonObject chamberObj = chamberItem.toObject();

        // 解析腔室编号
        int chamberNumber = chamberObj["chamber"].toInt();

        // 解析 modules 数组
        QJsonArray modulesArray = chamberObj["modules"].toArray();
        QVector<GlobalNetData::ModuleState> modules;
        for (const auto& moduleItem : modulesArray) {
            QJsonObject moduleObj = moduleItem.toObject();

            // 解析模块名称和状态
            QString moduleName = moduleObj["module"].toString();
            int moduleState = moduleObj["state"].toInt();

            // 创建 ModuleState 对象并添加到向量
            GlobalNetData::ModuleState moduleStateObj;
            moduleStateObj.module = moduleName;
            moduleStateObj.state = moduleState;
            modules.append(moduleStateObj);
        }

        // 创建 ChamberStatus 对象并添加到向量
        GlobalNetData::ChamberStatus chamberStatus;
        chamberStatus.chamber = chamberNumber;
        chamberStatus.modules = modules;
        result.chambers.append(chamberStatus);
    }

    return result;
}

GlobalNetData::TipStackStatus ParseMessageInfo::parseTipStack(const QString &json)
{
    GlobalNetData::TipStackStatus result;

    // 解析 JSON
    QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
    QJsonObject obj = doc.object();
    if(obj.isEmpty())
    {
        qDebug() << "obj is Empty.";
    }
    else
    {
        // 解析腔室号
        result.tabelId = obj["tableId"].toInt();

        // 解析模块名称
        result.module = obj["module"].toString();

        // 解析 state 数组
        QJsonArray stateArray = obj["state"].toArray();
        for (const auto& stateItem : stateArray) {
            QJsonObject stateObj = stateItem.toObject();

            // 解析容量、通道和数量
            int channel = stateObj["channel"].toInt();
            int count = stateObj["count"].toInt();

            // 创建 TipState 对象并添加到向量
            GlobalNetData::TipState tipState;
            tipState.channel = channel;
            tipState.count = count;
            result.state.append(tipState);
        }
    }

    return result;
}

GlobalNetData::ResetStatus ParseMessageInfo::parseReportResult(const QString &json)
{
    GlobalNetData::ResetStatus result;
    QJsonDocument loadDoc = QJsonDocument::fromJson(json.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("table_id"))
        {
            result.table_id = json["table_id"].toInt();
        }
        if(json.contains("result"))
        {
            result.result = json["result"].toInt();
        }
    }
    return result;
}

GlobalNetData::PCRTemperatureStatus ParseMessageInfo::parsePCRResult(const QString &json)
{
    GlobalNetData::PCRTemperatureStatus result;
    QJsonDocument loadDoc = QJsonDocument::fromJson(json.toUtf8());
    if(loadDoc.isObject())
    {
        QJsonObject json = loadDoc.object();
        if(json.contains("block1"))
        {
            result.block1 = json["block1"].toDouble() / 1000.0;
        }
        if(json.contains("block2"))
        {
            result.block2 = json["block2"].toDouble() / 1000.0;
        }
        if(json.contains("module_id"))
        {
            result.module_id = json["module_id"].toInt();
        }
        if(json.contains("lid"))
        {
            result.lid = json["lid"].toDouble() / 1000.0;
        }
    }
    return result;
}

GlobalNetData::AirFlueData ParseMessageInfo::jsonToChamberData(const QString &jsonString)
{
    GlobalNetData::AirFlueData airFlueData;

    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonString.toUtf8());
    QJsonObject jsonObject = jsonDoc.object();

    airFlueData.chamber = jsonObject["chamber"].toInt();
    airFlueData.pressure = jsonObject["pressure"].toDouble();
    airFlueData.ventilationRate = jsonObject["ventilation_rate"].toInt();

    return airFlueData;
}

QString ParseMessageInfo::createExecuteStr(int id,const WorkFlowTableData &config)
{
    QString executeStr;

    // 创建一个JSON对象
    QJsonObject jsonObj;

    // 设置"type"字段为固定值2
    jsonObj["type"] = 2;

    // 设置"id"字段为传入的id值
    jsonObj["id"] = id;

    //前置流程
    jsonObj["machine_pre_flow"] = hApp->m_setter->sysValue("workflow", "machine_pre_flow").toString();

    //后置流程
    jsonObj["machine_post_flow"] = hApp->m_setter->sysValue("workflow", "machine_post_flow").toString();

    // 设置"config"字段为config.sub_name
    jsonObj["config"] = config.subName;

    // 将JSON对象转换为字符串
    QJsonDocument jsonDoc(jsonObj);
    executeStr = jsonDoc.toJson(QJsonDocument::Compact);

    return executeStr;
}

QString ParseMessageInfo::createUVControlStr(int control, int chambers)
{
    QString executeStr;

    // 创建一个JSON对象
    QJsonObject jsonObj;

    // 设置"type"字段为固定值2
    jsonObj["control"] = control;

    int mode = 0;
    switch (chambers) {

    case UV::Cavity1:
        mode = 0;
        break;
    case UV::Cavity2:
        mode = 1;
        break;
    case UV::Cavity3:
        mode = 2;
        break;
    case UV::Cavity1 | UV::Cavity2:
        mode = 3;
        break;
    case UV::Cavity1 | UV::Cavity3:
        mode = 4;
        break;
    case UV::Cavity2 | UV::Cavity3:
        mode = 5;
        break;
    case UV::Cavity1 | UV::Cavity2 | UV::Cavity3:
        mode = 6;
        break;
    }

    // 设置"id"字段为传入的id值
    jsonObj["mode"] = mode;

    // 将JSON对象转换为字符串
    QJsonDocument jsonDoc(jsonObj);
    executeStr = jsonDoc.toJson(QJsonDocument::Compact);

    return executeStr;
}

/*-----------------------------------------------------------------
* @函数名称         handleAction
* @创建时间         2023-01-04
* @创建人           shuwenzhi
* @函数说明         处理流程动作
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void ParseMessageInfo::handleAction(GlobalNetData::GatherMessage msg)
{
    GlobalData::PosInfo posInfo = ConvertDataToFrame::convertToPosInfo(m_preMsg);
    GlobalData::EnumPosType pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
    NodeEnum::AcionIndex action = ConvertDataToFrame::convertToActionEnum(m_preMsg.actionName);

    //由状态 actionState 来控制动作开始与结束
    switch (action) {
    case NodeEnum::pre_process:
        Q_EMIT hApp->m_sigmanager->preHandleWorkFlow(m_preMsg.state);
        return;
    case NodeEnum::tc48_run_scheme:
        Q_EMIT hApp->m_sigmanager->updatePcrLabelStyle(msg.scheme_name, msg.state, ConvertDataToFrame::convertToPCRNameEnum(msg.module_id));
        return;
    case NodeEnum::workflow_waiting:
        Q_EMIT hApp->m_sigmanager->waitingWorkFlow(m_preMsg.node_message);
        return;
    case NodeEnum::claw_grab_aquire: //夹爪抓取
        if(m_preMsg.state == GlobalNetData::GatherMessage::START)
        {
            m_clawGrab = pos;
            handleClawGrabAquireOnStart();
        }
        else if(m_preMsg.state == GlobalNetData::GatherMessage::FINISH)
            handleClawGrabAquireOnFinish();
        break;
    case NodeEnum::claw_grab_deliver:   //夹爪放置
        if(m_preMsg.state == GlobalNetData::GatherMessage::START)
        {
            handleClawGrabDeliverOnStart();
            //若放置到转运位，则记录当前转运位
            if(pos == ConvertDataToFrame::convertToBoardNameEnum("转运位1") || pos == ConvertDataToFrame::convertToBoardNameEnum("转运位2") || pos == ConvertDataToFrame::convertToBoardNameEnum("转运位3"))
            {
                m_clawGrabInTransfer = pos;
            }
        }
        else if(m_preMsg.state == GlobalNetData::GatherMessage::FINISH)
            handleClawGrabDeliverOnFinish();
        break;
    case NodeEnum::liquid_squirt: //喷液
        handleSquirt();
        break;
    case NodeEnum::mag_ring_move: //磁环磁力架运动
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.boardState = m_preMsg.state?Status::Lengend_Finish:Status::Lengend_MagneticAbsorption;
        qDebug() << m_preMsg.storage << m_preMsg.actionName;
        break;
    case NodeEnum::mag_stick_move: //磁棒磁力架运动
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.boardState = m_preMsg.state?Status::Lengend_Finish:Status::Lengend_MagneticAbsorption;
        qDebug() << m_preMsg.storage << m_preMsg.actionName;
        break;
    case NodeEnum::magnentic_reset: //磁力架复位
        qDebug() << m_preMsg.actionName;
        handleMagnenticReset();
        return;
    case NodeEnum::heatseal_sealing: //热封
        pos = ConvertDataToFrame::convertToBoardNameEnum("热封模块");
        posInfo.boardState = Status::Lengend_HeatFilm;
        posInfo.state = m_preMsg.state;
        qDebug() << "热封";
        break;
    case NodeEnum::enable_shaker: //启动振荡
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.state = GlobalNetData::GatherMessage::START;
        posInfo.boardState = Status::Lengend_Oscillation;
        break;
    case NodeEnum::disable_shaker: //关闭振荡
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.state = GlobalNetData::GatherMessage::FINISH;
        posInfo.boardState = Status::Lengend_Oscillation;
        break;
    case NodeEnum::enable_heat: //启动加热
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.state = GlobalNetData::GatherMessage::START;
        posInfo.boardState = Status::Lengend_Heating;
        break;
    case NodeEnum::disable_heat: //关闭加热
        pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
        posInfo.state = GlobalNetData::GatherMessage::FINISH;
        posInfo.boardState = Status::Lengend_Heating;
        break;
    default:
        break;
    }

    //更新板位、孔状态
    if(GlobalData::NodeEnum::undefind != m_preMsg.actionId)
    {
        Q_EMIT hApp->m_sigmanager->updatePosInfo(pos, posInfo);
    }
    //更新主页面大节点状态
    if("流程完毕" == m_preMsg.actionName)
    {
        Q_EMIT hApp->m_sigmanager->finishedThread(static_cast<GlobalData::ThreadId>(m_preMsg.flowId),true);
    }
    else
    {
        int node = ConvertDataToFrame::convertToFlowNode(m_preMsg.stageMessage);
        if(-1 != node)
        {
            //更新圆形节点样式
            Q_EMIT hApp->m_sigmanager->updateProcessNode(static_cast<GlobalData::ThreadId>(m_preMsg.flowId),node);
        }
    }
}

void ParseMessageInfo::handleMagnenticReset()
{
    GlobalData::PosInfo posInfo = ConvertDataToFrame::convertToPosInfo(m_preMsg);
    Chamber::Cavity cav = ConvertDataToFrame::convertToCavityID(m_preMsg.tableId);
    posInfo.boardState = Status::Lengend_Finish;

    if(Chamber::Cavity1 == cav)
    {
        qDebug() << "reset mannentic 1";
        Q_EMIT hApp->m_sigmanager->updatePosInfo(ConvertDataToFrame::convertToBoardNameEnum("磁环磁力架1"),posInfo);
        Q_EMIT hApp->m_sigmanager->updatePosInfo(ConvertDataToFrame::convertToBoardNameEnum("磁棒磁力架"),posInfo);
        //gl_lite有磁环磁力架2
        Q_EMIT hApp->m_sigmanager->updatePosInfo(ConvertDataToFrame::convertToBoardNameEnum("磁环磁力架2"),posInfo);
    }
    else
    {
        qDebug() << "reset mannentic 3";
        Q_EMIT hApp->m_sigmanager->updatePosInfo(ConvertDataToFrame::convertToBoardNameEnum("磁环磁力架2"),posInfo);
    }
}

void ParseMessageInfo::handleClawGrabAquireOnStart()
{
    //高亮利器盒/转运位边框
    isUpdatePolygonBorderColor(true);
}

void ParseMessageInfo::handleClawGrabAquireOnFinish()
{
    //熄灭利器盒/转运位边框
    isUpdatePolygonBorderColor(false);
}

void ParseMessageInfo::handleClawGrabDeliverOnStart()
{
    //高亮利器盒/转运位边框
    isUpdatePolygonBorderColor(true);
}

void ParseMessageInfo::handleClawGrabDeliverOnFinish()
{
    GlobalData::EnumPosType topos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);
    GlobalData::EnumPosType fromPos = m_clawGrab;

    qDebug() << "从" << ConvertDataToFrame::convertToBoardName(fromPos) << "放置到" << m_preMsg.storage;

    //放置到热封模块
    if(ConvertDataToFrame::convertToBoardNameEnum("热封模块") == topos)
    {
        if(ConvertDataToFrame::convertToBoardNameEnum("热封膜片") == fromPos)
        {

        }else
        {
            Q_EMIT hApp->m_sigmanager->transferBorad(fromPos,topos,m_clawGrabInTransfer);
        }
    }else if(ConvertDataToFrame::convertToBoardNameEnum("1000ul Tip头位") == topos || ConvertDataToFrame::convertToBoardNameEnum("200ul Tip头位1") == topos || ConvertDataToFrame::convertToBoardNameEnum("200ul Tip头位2") == topos || ConvertDataToFrame::convertToBoardNameEnum("200ul Tip头位3") == topos)
    {
        Q_EMIT hApp->m_sigmanager->updateTipBox(topos);
    }
    else
    {
        Q_EMIT hApp->m_sigmanager->transferBorad(fromPos, topos, m_clawGrabInTransfer);
    }

    m_clawGrab = PT_NOT_DEFINE;

    //熄灭利器盒/转运位边框
    isUpdatePolygonBorderColor(false);
}

void ParseMessageInfo::isUpdatePolygonBorderColor(bool option)
{
    GlobalData::EnumPosType deliverPos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);

    //true为高亮，false为置灰
    Q_EMIT hApp->m_sigmanager->updatePolygonBorderColor(deliverPos,option);
}

void ParseMessageInfo::handleSquirt()
{
    GlobalData::EnumPosType pos = ConvertDataToFrame::convertToBoardNameEnum(m_preMsg.storage);

    if(pos != ConvertDataToFrame::convertToBoardNameEnum("废液槽1") && pos != ConvertDataToFrame::convertToBoardNameEnum("废液槽2"))
            return;

    if(m_preMsg.state == 0)
        Q_EMIT hApp->m_sigmanager->updatePolygonBorderColor(pos,true);
    else if(m_preMsg.state == 1)
        Q_EMIT hApp->m_sigmanager->updatePolygonBorderColor(pos,false);
}
