#ifndef CONVERTDATATOFRAME_H
#define CONVERTDATATOFRAME_H

#include <QObject>
#include <QMap>

#include "global.h"
#include "GlobalNetDataDef.h"
#include "controller/dbmanager.h"

class ConvertDataToFrame : QObject
{
    Q_OBJECT
public:
    ConvertDataToFrame(QObject *parent = nullptr);
    static void initData();
    static void initActionNode();
    static void initActionPos();
    static void initFlowNodes(QStringList);
    static void initMouduleTranslate();
    static int convertToFlowNode(const QString& msg);
    static QString translateToCN(const QString& msg);
    static GlobalData::NodeEnum::AcionIndex convertToActionEnum(const QString& msg);
    static GlobalData::EnumPosType convertToBoardNameEnum(const QString& msg);
    static QString convertToBoardName(const GlobalData::EnumPosType& pos);
    static GlobalData::PosInfo convertToPosInfo(const GlobalNetData::GatherMessage& msg);
    static GlobalData::ThreadId convertToThreadID(int id);
    static Chamber::Cavity convertToCavityID(int tableID);
    static WorkFlow::ExpStatus connvertToExtState(GlobalNetData::machine_state);
    static GlobalData::EnumPosType convertToPCRNameEnum(int moduleId);

private:
    static QMap<QString,int> m_mapNodes;
    static QMap<QString,StorageInfo> m_mapPos;
    static QVector<QString> m_flowNodes;
    static QMap<QString,QString> m_moduleEnToCN;
    static QMap<int, QString> m_mapPCR;
};

#endif // CONVERTDATATOFRAME_H
