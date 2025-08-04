#include "convertdatatoframe.h"
#include "application.h"

#include <QTimer>

using namespace GlobalData;

QMap<QString,int> ConvertDataToFrame::m_mapNodes;
QMap<QString,StorageInfo> ConvertDataToFrame::m_mapPos;
QVector<QString> ConvertDataToFrame::m_flowNodes;
QMap<QString,QString> ConvertDataToFrame::m_moduleEnToCN;
QMap<int, QString> ConvertDataToFrame::m_mapPCR;

ConvertDataToFrame::ConvertDataToFrame(QObject *parent)
    :QObject(parent)
{
}

void ConvertDataToFrame::initData()
{
    initActionNode();
    initActionPos();
    initMouduleTranslate();
}

void ConvertDataToFrame::initActionNode()
{
    m_mapNodes = DBManager::instance()->listNode(); 
}

void ConvertDataToFrame::initActionPos()
{
    m_mapPos = DBManager::instance()->listBoardInfo();

    m_mapPCR.insert(10, "温循模块1");
    m_mapPCR.insert(19, "温循模块2");
}

void ConvertDataToFrame::initFlowNodes(QStringList processNames)
{
    m_flowNodes.clear();
    for(const QString& node : processNames)
        m_flowNodes.append(node);
}

void ConvertDataToFrame::initMouduleTranslate()
{
    m_moduleEnToCN["DoorLocks"] = "门锁";
    m_moduleEnToCN["TipDustbin"] = "利器盒";
    m_moduleEnToCN["WasteTank"] = "废液槽";
    m_moduleEnToCN["TransferPette"] = "机械臂";
    m_moduleEnToCN["CoolStoreNucleicAcid"] = "核酸冷存位";
    m_moduleEnToCN["CoolStoreOriginal"] = "原始管冷存位";
    m_moduleEnToCN["HeatSeal"] = "热封";
    m_moduleEnToCN["MagStick"] = "磁棒磁力架";
    m_moduleEnToCN["PCR"] = "PCR模块";
    m_moduleEnToCN["Peripheral"] = "外设模块";
    m_moduleEnToCN["Power"] = "电源模块";
    m_moduleEnToCN["Shaker"] = "加热振荡模块";
    m_moduleEnToCN["TipStack"] = "堆栈模块";
    m_moduleEnToCN["Transport"] = "转运模块";
    m_moduleEnToCN["UVLight"] = "紫外灯";
    m_moduleEnToCN["Airflue"] = "风道模块";
    m_moduleEnToCN["NormalShaker"] = "常温振荡模块";
    m_moduleEnToCN["CoolStoreLibrary"] = "文库冷存位";
    m_moduleEnToCN["MagRing"] = "磁环磁力架";
}

QString ConvertDataToFrame::translateToCN(const QString &msg)
{
    return m_moduleEnToCN.value(msg).isEmpty()?msg:m_moduleEnToCN.value(msg);
}

int ConvertDataToFrame::convertToFlowNode(const QString &msg)
{
    if(!msg.isEmpty() && m_flowNodes.contains(msg))
        return m_flowNodes.indexOf(msg);
    else
        return -1;
}

EnumPosType ConvertDataToFrame::convertToBoardNameEnum(const QString &msg)
{
    GlobalData::EnumPosType pos = static_cast<GlobalData::EnumPosType>(m_mapPos.value(msg).storageId);
    if(PT_NOT_DEFINE == pos && !msg.isEmpty())
        qCritical() << QString("error pos: ") +  msg;
    return pos;
}

QString ConvertDataToFrame::convertToBoardName(const GlobalData::EnumPosType &pos)
{
    QMap<QString, StorageInfo>::const_iterator it;
    for (it = m_mapPos.begin(); it != m_mapPos.end(); ++it) {
            const StorageInfo &value = it.value();
            if (value.storageId == pos) {
                return it.key();
            }
        }

    return QString();
}

PosInfo ConvertDataToFrame::convertToPosInfo(const GlobalNetData::GatherMessage &msg)
{
    PosInfo posInfo;
    posInfo.index = msg.holeIndex;
    posInfo.size = msg.quantity;
    posInfo.name = msg.actionName;
    if(msg.state == GlobalNetData::GatherMessage::START)
    {
        posInfo.state = Status::Circle_Running;

    }
    else
    {
        //若为取头，则不查询余量，直接判为空
        if(msg.actionName == "扎取TIP头")
            posInfo.state = Status::Circle_Empty;
        else
        {
            int volume = DBManager::instance()->getLiquidVolum(msg.storage, msg.holeIndex);

            if(msg.storage == "磁棒磁力架")
                qDebug() << msg.storage << msg.holeIndex << "液体余量为：" << volume;

            if(volume == 0)
            {
                //若为液体，且没有余量则标记为污染状态
                posInfo.state = Status::Circle_Pullute;
                qDebug() << msg.storage << msg.holeIndex << "液体余量为：" << volume;
            }
            else if(volume > 0)
            {
                posInfo.state = Status::Circle_Liquid;
            }
            else if(volume == -1)
            {
                posInfo.state = Status::Circle_Empty;
                qDebug() << "不存在该位置：" << msg.storage << msg.holeIndex;
            }
        }
    }

    return posInfo;
}

ThreadId ConvertDataToFrame::convertToThreadID(int id)
{
    return static_cast<ThreadId>(id);
}

Chamber::Cavity ConvertDataToFrame::convertToCavityID(int tableID)
{
    if(1 == tableID)
        return Chamber::Cavity1;
    else if(2 == tableID)
        return Chamber::Cavity2;
    else if(3 == tableID)
        return Chamber::Cavity3;
    else
        return Chamber::NonCavity;
}

WorkFlow::ExpStatus ConvertDataToFrame::connvertToExtState(GlobalNetData::machine_state state)
{
    WorkFlow::ExpStatus status = WorkFlow::Exp_Running;
    switch (state) {
    case GlobalNetData::RUNNING:
        status = WorkFlow::Exp_Running;
        break;
    case GlobalNetData::PAUSE:
        status = WorkFlow::Exp_Pause;
        break;
    case GlobalNetData::STOP:
        status = WorkFlow::Exp_Stop;
        break;
    case GlobalNetData::COMPLETE:
        status = WorkFlow::Exp_Finish;
        break;
    case GlobalNetData::MALFUNCTIONING:
        status = WorkFlow::Exp_Fault;
        break;
    default:
        break;
    }
    return status;
}

GlobalData::NodeEnum::AcionIndex ConvertDataToFrame::convertToActionEnum(const QString &msg)
{
    if(m_mapNodes.contains(msg))
    {
        return static_cast<GlobalData::NodeEnum::AcionIndex>(m_mapNodes.value(msg));
    }
    else
    {
        qDebug() << "节点名称错误，不含有此节点：" << msg;
        return GlobalData::NodeEnum::undefind;
    }
}

GlobalData::EnumPosType ConvertDataToFrame::convertToPCRNameEnum(int moduleId)
{
    return convertToBoardNameEnum(m_mapPCR.value(moduleId));
}
