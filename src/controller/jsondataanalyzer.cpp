#include "jsondataanalyzer.h"
#include "data/global.h"
#include "data/convertdatatoframe.h"
#include "data/define.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QThread>
#include <QSqlError>
#include <QCoreApplication>
#include <QFile>

const QString WORKFLOWTABLE = "workflow_config";
const QString WORKFLOWTABLECOLNAME = "sub_c_name";
const QString PROCESSTABLE = "process_table_config";
const QString PROCESSTABLECOLNAME = "config_name";
const QString PCRTABLE = "pcr_config";
const QString PCRTABLECOLNAME = "name";
const QString MATERIALTABLE = "material_kb";
const QString MATERIALTABLECOLNAME = "material_kb_name";
const QString SQUIRTTABLE = "dp_strategy_squirt";
const QString BLOWTABLE = "dp_strategy_blow";
const QString ASPIRATETABLE = "dp_strategy_aspirate";
const QString STRATEGYCOLNAME = "strategy_name";
const QString HEATSEALTABLE = "heat_seal_strategy";

JsonDataAnalyzer *JsonDataAnalyzer::m_jsonAnalyzer =  nullptr;

JsonDataAnalyzer::JsonDataAnalyzer(QObject *parent) : QObject(parent)
{
    qRegisterMetaType<Status::ParsingDataProcess>("Status::ParsingDataProcess");
    qRegisterMetaType<Status::ImportType>("Status::ImportType");

    connect(hApp->m_sigmanager, &SignalManager::handleExportData, this, &JsonDataAnalyzer::onHandleExportData);
    connect(hApp->m_sigmanager, &SignalManager::handleImportData, this, &JsonDataAnalyzer::onHandleImportData);
    connect(hApp->m_sigmanager, &SignalManager::cancelImport, this, &JsonDataAnalyzer::onCancelImport);
}

JsonDataAnalyzer *JsonDataAnalyzer::instance()
{
    if(nullptr == m_jsonAnalyzer)
    {
        m_jsonAnalyzer = new JsonDataAnalyzer();
    }

   return m_jsonAnalyzer;
}

//导出入口
void JsonDataAnalyzer::onHandleExportData(const QMap<QString, WorkFlowTableData> &mapCheckedSchemes)
{
    QString result = parseSchemeMaterials(mapCheckedSchemes);
    //导出完成
    Q_EMIT hApp->m_sigmanager->finishedExportData(result);
}

//从中位机json获取该流程中所用的策略和台面名称
QString JsonDataAnalyzer::parseSchemeMaterials(const QMap<QString, WorkFlowTableData> &mapCheckedSchemes)
{
    m_materialsCNode << "tc48_update_scheme" << "liquid_aspirate" << "liquid_squirt" \
                     << "liquid_mix" << "pre_process";

    SchemeMaterialsName schemeMaterialsName;

    for(const WorkFlowTableData &data : mapCheckedSchemes)
    {
        QJsonDocument jsonDocument = QJsonDocument::fromJson(data.subConfig.toUtf8());

        if (jsonDocument.isNull())
        {
            qWarning() << "解析中位机流程json失败！.";
            return QString();
        }

        QJsonObject jsonObject = jsonDocument.object();
        if (jsonObject.isEmpty())
        {
            qWarning() << "JSON object is empty.";
            return QString();
        }

        //流程名称
        if(!data.subCName.isEmpty() && !schemeMaterialsName.schemeNameVector.contains(data.subCName))
        {
            schemeMaterialsName.schemeNameVector << data.subCName;
        }

        QJsonArray configArray = jsonObject["config"].toArray();

        //从中位机流程json中解析每一个CNode节点
        for(int i = 0; i < configArray.size(); ++i)
        {
            QJsonObject nodeObject = configArray[i].toObject();

            if(!m_materialsCNode.contains(nodeObject["c_node"].toString()))
            {
                continue;
            }

            //台面名称
            if(nodeObject.contains("table_config_name"))
            {
                QString processTableName = nodeObject["table_config_name"].toString();
                if(!processTableName.isEmpty() && !schemeMaterialsName.processTableNameVector.contains(processTableName))
                {
                    schemeMaterialsName.processTableNameVector << processTableName;
                }
                continue;
            }

            //补偿策略
            if(nodeObject.contains("compen_strategy"))
            {
                QString compenStrategy = nodeObject["compen_strategy"].toString();
                if(!compenStrategy.isEmpty() && !schemeMaterialsName.compenStrategyVector.contains(compenStrategy))
                {
                    schemeMaterialsName.compenStrategyVector << compenStrategy;
                }
            }

            //吸液策略
            if(nodeObject.contains("aspirate_strategy"))
            {
                QString aspirateStrategy = nodeObject["aspirate_strategy"].toString();
                if(!aspirateStrategy.isEmpty() && !schemeMaterialsName.aspirateStrategyVector.contains(aspirateStrategy))
                {
                    schemeMaterialsName.aspirateStrategyVector << aspirateStrategy;
                }
            }

            //喷液策略
            if(nodeObject.contains("squirt_strategy"))
            {
                QString squirtStrategy = nodeObject["squirt_strategy"].toString();
                if(!squirtStrategy.isEmpty() && !schemeMaterialsName.squirtStrategyVector.contains(squirtStrategy))
                {
                    schemeMaterialsName.squirtStrategyVector << squirtStrategy;
                }
            }

            //吹打策略
            if(nodeObject.contains("mix_strategy"))
            {
                QString blowStrategy = nodeObject["mix_strategy"].toString();
                if(!blowStrategy.isEmpty() && !schemeMaterialsName.blowStrategyVector.contains(blowStrategy))
                {
                    schemeMaterialsName.blowStrategyVector << blowStrategy;
                }
            }

            //PCR策略
            if(nodeObject.contains("tc48_schema"))
            {
                QString tc48Scheme = nodeObject["tc48_schema"].toString();
                if(!tc48Scheme.isEmpty() && !schemeMaterialsName.tc48SchemeVector.contains(tc48Scheme))
                {
                    schemeMaterialsName.tc48SchemeVector << tc48Scheme;
                }
                continue;
            }
        }
    }

    QString json = createMaterialsJson(schemeMaterialsName);
    return json;
}

//从台面获取热封策略
QJsonObject JsonDataAnalyzer::getHeatSealStrategy(const QJsonObject &ptConfigObj)
{
    QJsonObject obj;

    if(!ptConfigObj.contains("sealing_strategy"))
    {
        qDebug() << "台面 pt_config json 不含有 sealing_strategy";
        obj["status"] = "error";
        obj["error_message"] = "台面配置中不含有热封策略";
        obj["strategy"] = QJsonObject();
        return obj;
    }

    QString heatSealStrategyName = ptConfigObj["sealing_strategy"].toString();

    if(heatSealStrategyName.isEmpty())
    {
        qDebug() << "该流程不涉及热封策略";
        obj["status"] = "not_needed";
        obj["error_message"] = "";
        obj["strategy"] = QJsonObject();
        return obj;
    }
    else
    {
        QJsonObject strategyObj = DBManager::instance()->getSingleHeatSealStrategy(heatSealStrategyName);
        if (strategyObj.isEmpty())
        {
            qDebug() << "未在热封策略表中找到：" << heatSealStrategyName;
            obj["status"] = "error";
            obj["error_message"] = QString("未在热封策略表中找到：%1").arg(heatSealStrategyName);
            obj["strategy"] = QJsonObject();
        }
        else
        {
            obj["status"] = "success";
            obj["strategy"] = strategyObj;
        }

        return obj;
    }
}

//组成策略json
QString JsonDataAnalyzer::createMaterialsJson(const SchemeMaterialsName &schemeMaterials)
{
    QJsonObject result;

    //获取并添加流程信息
    QJsonArray schemeArray;
    if(!schemeMaterials.schemeNameVector.isEmpty())
    {
        QMap<QString, QJsonObject> map1 = DBManager::instance()->getSchemeTable(schemeMaterials.schemeNameVector);
        if(map1.isEmpty())
        {
            qDebug() << "获取流程信息为空！";

            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取流程信息为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map1)
        {
            schemeArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["WorkFlowTableData"] = schemeArray;

    //获取并添加台面信息
    QJsonArray tableArray;
    //载架信息
    QJsonArray carrierArray;
    //热封策略
    QJsonArray heatSealArray;
    //已获取的载架id
    QVector<int> alreadyGetId;
    if(!schemeMaterials.processTableNameVector.isEmpty())
    {
        QMap<QString, QJsonObject> map2 = DBManager::instance()->getProcessTable(schemeMaterials.processTableNameVector);
        if(map2.isEmpty())
        {
            qDebug() << "获取台面信息为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取台面信息为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map2)
        {
            //获取台面信息
            tableArray.append(QJsonValue::fromVariant(obj));

            //获取载架信息
            int carrierId = obj["carrier_table"].toInt();
            if(alreadyGetId.contains(carrierId))
            {
                continue;
            }
            QJsonObject carrierObj = DBManager::instance()->getSingleCarrierTable(carrierId);

            if(!carrierObj.isEmpty())
            {
                carrierArray.append(QJsonValue::fromVariant(carrierObj));
                alreadyGetId << carrierId;
            }
            else
            {
                qDebug() << "获取载架信息为空！";
                QJsonObject errorObj;
                errorObj["status"] = "error";
                errorObj["error_message"] = "获取载架信息为空！";

                QJsonDocument errorDoc(errorObj);
                return QString(errorDoc.toJson(QJsonDocument::Compact));
            }

            //获取热封策略
            if(!obj.contains("pt_config"))
            {
                qDebug() << "获取pt_config为空！";
                QJsonObject errorObj;
                errorObj["status"] = "error";
                errorObj["error_message"] = "获取pt_config为空！";

                QJsonDocument errorDoc(errorObj);
                return QString(errorDoc.toJson(QJsonDocument::Compact));
            }
            else
            {
                //获取热封策略
                QJsonObject obj1 = getHeatSealStrategy(obj["pt_config"].toObject());
                QString res = obj1["status"].toString();

                if(res == "error")
                {
                    qDebug() << "获取热封策略失败！";

                    QJsonObject errorObj;
                    errorObj["status"] = "error";
                    errorObj["error_message"] = obj1["error_message"].toString();

                    QJsonDocument errorDoc(errorObj);
                    return QString(errorDoc.toJson(QJsonDocument::Compact));
                }
                else
                {
                    heatSealArray.append(QJsonValue::fromVariant(obj1["strategy"].toObject()));
                }
            }
        }
    }
    result["ProcessTableData"] = tableArray;
    result["CarrierTableData"] = carrierArray;
    result["HeatSealTableData"] = heatSealArray;

    //获取并添加PCR策略
    QJsonArray pcrArray;
    if(!schemeMaterials.tc48SchemeVector.isEmpty())
    {
        QMap<QString, QJsonObject> map3 = DBManager::instance()->getPCRStrategy(schemeMaterials.tc48SchemeVector);
        if(map3.isEmpty())
        {
            qDebug() << "获取PCR策略为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取PCR策略为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map3)
        {
            pcrArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["PCRTableData"] = pcrArray;

    //获取并添加补偿策略
    QJsonArray materialArray;
    if(!schemeMaterials.compenStrategyVector.isEmpty())
    {
        QMap<QString, QJsonObject> map4 = DBManager::instance()->getMaterials(schemeMaterials.compenStrategyVector);
        if(map4.isEmpty())
        {
            qDebug() << "获取补偿策略为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取补偿策略为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map4)
        {
            materialArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["MateriaTableData"] = materialArray;

    //获取并添加吸液策略
    QJsonArray aspirateArray;
    if(!schemeMaterials.aspirateStrategyVector.isEmpty())
    {
        QMap<QString, QJsonObject> map5 = DBManager::instance()->getAspirateStrategy(schemeMaterials.aspirateStrategyVector);
        if(map5.isEmpty())
        {
            qDebug() << "获取吸液策略为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取吸液策略为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map5)
        {
            aspirateArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["AspirateStrategyTableData"] = aspirateArray;

    //获取并添加喷液策略
    QJsonArray squirtArray;
    if(!schemeMaterials.squirtStrategyVector.isEmpty())
    {
        QMap<QString, QJsonObject> map6 = DBManager::instance()->getSquirtStrategy(schemeMaterials.squirtStrategyVector);
        if(map6.isEmpty())
        {
            qDebug() << "获取喷液策略为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取喷液策略为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map6)
        {
            squirtArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["SquirtStrategyTableData"] = squirtArray;

    //获取并添加吹打策略
    QJsonArray blowArray;
    if(!schemeMaterials.blowStrategyVector.isEmpty())
    {
        QMap<QString, QJsonObject> map7 = DBManager::instance()->getBlowStrategy(schemeMaterials.blowStrategyVector);
        if(map7.isEmpty())
        {
            qDebug() << "获取吹打策略为空！";
            QJsonObject errorObj;
            errorObj["status"] = "error";
            errorObj["error_message"] = "获取吹打策略为空！";

            QJsonDocument errorDoc(errorObj);
            return QString(errorDoc.toJson(QJsonDocument::Compact));
        }

        for(auto &obj : map7)
        {
            blowArray.append(QJsonValue::fromVariant(obj));
        }
    }
    result["BlowStrategyTableData"] = blowArray;

    QJsonDocument doc(result);
    return QString(doc.toJson(QJsonDocument::Compact));
}

//导入入口
void JsonDataAnalyzer::onHandleImportData(const QString &result)
{
    Status::ParsingDataProcess type;
    Status::ImportType importType;

    m_overWriteAll = false;

    importType = parseImportSchemeMaterials(result);

    if(importType == Status::Succefully)
    {
        type = Status::FINISH_DONE;
        DBManager::instance()->commitTransaction();
    }
    else
    {
        type = Status::ERROR;
        DBManager::instance()->rollbackTransaction();
    }

    //导入完成
    m_cancelled = false;

    Q_EMIT hApp->m_sigmanager->finishedImportData(type, importType);
}

//处理导入主逻辑
Status::ImportType JsonDataAnalyzer::parseImportSchemeMaterials(const QString &result)
{
    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_PARSING_DATA, Status::Import_Ing);

    //获取结构体
    SchemeAllMaterials schemeMaterials = parseJsonToSchemeMaterials(result);
    QThread::sleep(2);
    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_IMPORT_SCHEME, Status::Import_Ing);

    //开启事务
    DBManager::instance()->startTransaction();

    //检查重名并上传流程
    if(!handleAllScheme(schemeMaterials.schemeVector))
    {
        return Status::Import_WorkFlow_Error;
    }
    QThread::sleep(2);
    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_IMPORT_TABLE, Status::Succefully);

    QCoreApplication::processEvents();

    //检查重名并上传载架、台面
    if(!handleAllTable(schemeMaterials.processTableVector, schemeMaterials.carrierTableVector))
    {
        return Status::Import_ProcessTable_Error;
    }

    QThread::sleep(2);
    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_IMPORT_STRATEGY, Status::Succefully);

    QCoreApplication::processEvents();

    //检查重名并上传策略
    if(!handleAllStrategy(schemeMaterials))
    {
        return Status::Import_Strategy_Error;
    }

    QThread::sleep(2);
    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_IMPORT_PCR, Status::Succefully);

    QCoreApplication::processEvents();

    //检查重名并上传PCR
    if(!handleAllPCR(schemeMaterials.tc48SchemeVector))
    {
        return Status::Import_PCR_Error;
    }

    QThread::sleep(4);
    QCoreApplication::processEvents();
    if(m_cancelled)
    {
        return Status::Import_Cancel;
    }

    Q_EMIT hApp->m_sigmanager->finishedImportData(Status::FINISH_DONE, Status::Succefully);

    m_overWriteAll = false;

    return Status::Succefully;
}

//将导入json组为结构体
SchemeAllMaterials JsonDataAnalyzer::parseJsonToSchemeMaterials(const QString &result)
{
    SchemeAllMaterials schemeMaterials;
    QJsonDocument doc = QJsonDocument::fromJson(result.toUtf8());
    if(doc.isNull())
        return schemeMaterials;

    QJsonObject rootObj = doc.object();
    if(rootObj.isEmpty())
    {
        return schemeMaterials;
    }

    //吸液策略
    if(rootObj.contains("AspirateStrategyTableData"))
    {
        QJsonArray array = rootObj["AspirateStrategyTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            AspirateStrategyTableData data;

            data.preAspirateVlume = obj["pre_aspirate_volume"].toInt();
            data.aspirateCompensateVolume = obj["aspirate_compensate_volume"].toInt();
            data.firstVolumeRatio = obj["first_volume_ratio"].toInt();
            data.secondVolumeRatio = obj["second_volume_ratio"].toInt();
            data.aspirateSpeed_1 = obj["aspirate_speed_1"].toInt();
            data.aspirateSpeed_2 = obj["aspirate_speed_2"].toInt();
            data.aspirateWaitTime = obj["aspirate_wait_time"].toInt();
            data.underLiquidWaitTime = obj["underliquid_wait_time"].toInt();
            data.squirtTrimVolume = obj["squirt_trim_volume"].toInt();
            data.squirtTrimSpeed = obj["squirt_trim_speed"].toInt();
            data.leaveLiquidZSpeed = obj["leave_liquid_z_speed"].toInt();
            data.leaveLiquidZPosition = obj["leave_liquid_z_position"].toInt();
            data.postAspirateSpeed = obj["post_aspirate_speed"].toInt();
            data.postAspirateVolume = obj["post_aspirate_volume"].toInt();
            data.strategyName = obj["strategy_name"].toString();
            data.transferpetteConfigId = obj["transferpette_config_id"].toInt();
            data.aspirateSquirtWaitTime = obj["aspirate_squirt_wait_time"].toInt();
            data.cname = obj["c_name"].toString();

            schemeMaterials.aspirateStrategyVector << data;
        }
    }

    //喷液策略
    if(rootObj.contains("SquirtStrategyTableData"))
    {
        QJsonArray array = rootObj["SquirtStrategyTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            SquirtStrategyTableData data;

            data.strategyName = obj["strategy_name"].toString();
            data.firstVolumeRatio = obj["first_volume_ratio"].toInt();
            data.squirtSpeed_1 = obj["squirt_speed_1"].toInt();
            data.firstWaitTime = obj["first_wait_time"].toInt();
            data.secondVolumeRatio = obj["second_volume_ratio"].toInt();
            data.squirtCompensateVolume = obj["squirt_compensate_volume"].toInt();
            data.squirtSpeed_2 = obj["squirt_speed_2"].toInt();
            data.secondWaitTime = obj["second_wait_time"].toInt();
            data.leaveLiquidZPosition = obj["leave_liquid_z_position"].toInt();
            data.leaveLiquidZSpeed = obj["leave_liquid_z_speed"].toInt();
            data.postAspirateVolume = obj["post_aspirate_volume"].toInt();
            data.postAspirateSpeed = obj["post_aspirate_speed"].toInt();
            data.transferpetteConfigId = obj["transferpette_config_id"].toInt();
            data.cname = obj["c_name"].toString();

            schemeMaterials.squirtStrategyVector << data;
        }
    }

    //吹打策略
    if(rootObj.contains("BlowStrategyTableData"))
    {
        QJsonArray array = rootObj["BlowStrategyTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            BlowStrategyTableData data;

            data.strategyName = obj["strategy_name"].toString();
            data.firstAspirateRatio_1 = obj["first_aspirate_ratio_1"].toInt();
            data.firstAspirateSpeed_1 = obj["first_aspirate_speed_1"].toInt();
            data.firstAspirateRatio_2 = obj["first_aspirate_ratio_2"].toInt();
            data.firstAspirateSpeed_2 = obj["first_aspirate_speed_2"].toInt();
            data.firstAspirateWait_1 = obj["first_aspirate_wait_1"].toInt();
            data.firstAspirateWait_2 = obj["first_aspirate_wait_2"].toInt();
            data.blowRatio = obj["blow_ratio"].toInt();
            data.blowSpeed = obj["blow_speed"].toInt();
            data.lastSquirtCompensateVolume = obj["last_squirt_compensate_volume"].toInt();
            data.lastSquirtRatio_1 = obj["last_squirt_ratio_1"].toInt();
            data.lastSquirtSpeed_1 = obj["last_squirt_speed_1"].toInt();
            data.leaveLiquidZPosition = obj["leave_liquid_z_position"].toInt();
            data.leaveLiquidZSpeed = obj["leave_liquid_z_speed"].toInt();
            data.postAspirateVolume = obj["post_aspirate_volume"].toInt();
            data.postAspirateSpeed = obj["post_aspirate_speed"].toInt();
            data.lastSquirtRatio_2 = obj["last_squirt_ratio_2"].toInt();
            data.lastSquirtWait_1 = obj["last_squirt_wait_1"].toInt();
            data.preAspirateVolume = obj["pre_aspirate_volume"].toInt();
            data.transferpetteConfigId = obj["transferpette_config_id"].toInt();
            data.lastSquirtWait_2 = obj["last_squirt_wait_2"].toInt();
            data.lastSquirtSpeed_2 = obj["last_squirt_speed_2"].toInt();
            data.cname = obj["c_name"].toString();

            schemeMaterials.blowStrategyVector << data;
        }
    }

    //补偿策略
    if(rootObj.contains("MateriaTableData"))
    {
        QJsonArray array = rootObj["MateriaTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            MateriaTableData data;

            data.kValue = obj["k_value"].toInt();
            data.bValue = obj["b_value"].toInt();
            data.material = obj["material"].toString();
            data.materialKbName = obj["material_kb_name"].toString();
            data.cname = obj["c_name"].toString();

            schemeMaterials.compenStrategyVector << data;
        }
    }

    //热封策略
    if(rootObj.contains("HeatSealTableData"))
    {
        QJsonArray array = rootObj["HeatSealTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            HeatSealTableData data;

            data.cname = obj["c_name"].toString();
            data.sealTime = obj["seal_time"].toInt();
            data.strategyName = obj["strategy_name"].toString();
            data.targetTem = obj["target_temperature"].toInt();

            schemeMaterials.heatSealStrategyVector << data;
        }
    }

    //PCR策略
    if(rootObj.contains("PCRTableData"))
    {
        QJsonArray array = rootObj["PCRTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            PCRTableData data;

            data.name = obj["name"].toString();

            QJsonDocument jsonDoc(obj["scheme"].toObject());
            data.scheme = jsonDoc.toJson(QJsonDocument::Compact);

            schemeMaterials.tc48SchemeVector << data;
        }
    }

    //台面策略
    if(rootObj.contains("ProcessTableData"))
    {
        QJsonArray array = rootObj["ProcessTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            ProcessTableData data;

            data.configName = obj["config_name"].toString();

            QJsonDocument jsonDoc1(obj["pt_config"].toObject());
            data.ptConfig = jsonDoc1.toJson(QJsonDocument::Compact);

            data.carrierTable = obj["carrier_table"].toInt();

            QJsonDocument jsonDoc2(obj["table_ui_config"].toObject());
            data.tableUiConfig = jsonDoc2.toJson(QJsonDocument::Compact);

            schemeMaterials.processTableVector << data;
        }
    }

    //载架策略
    if(rootObj.contains("CarrierTableData"))
    {
        QJsonArray array = rootObj["CarrierTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            CarrierTableData data;

            data.configName = obj["config_name"].toString();

            QJsonDocument jsonDoc1(obj["ct_config"].toObject());
            data.ct_config = jsonDoc1.toJson(QJsonDocument::Compact);

            schemeMaterials.carrierTableVector << data;
        }
    }

    //流程信息
    if(rootObj.contains("WorkFlowTableData"))
    {
        QJsonArray array = rootObj["WorkFlowTableData"].toArray();
        for(const QJsonValue &value : array)
        {
            QJsonObject obj = value.toObject();
            WorkFlowTableData data;

            data.subName = obj["sub_name"].toString();
            data.subCName = obj["sub_c_name"].toString();

            QJsonDocument jsonDoc1(obj["sub_config"].toObject());
            data.subConfig = jsonDoc1.toJson(QJsonDocument::Compact);

            data.isConfig = obj["is_config"].toInt();

            QJsonDocument jsonDoc2(obj["sub_ui"].toObject());
            data.subUi = jsonDoc2.toJson(QJsonDocument::Compact);

            data.flux = obj["flux"].toInt();
            data.createTime = QDateTime::fromString(obj["create_time"].toString(), "yyyy-MM-dd HH:mm:ss.zzz");
            data.modifyTime = QDateTime::fromString(obj["modify_time"].toString(), "yyyy-MM-dd HH:mm:ss.zzz");
            data.description = obj["description"].toString();
            data.isChildNode = obj["is_child_node"].toBool();
            data.isMachine = obj["is_machine"].toString();

            schemeMaterials.schemeVector << data;
        }
    }
    return schemeMaterials;
}

//检查重名并上传流程
bool JsonDataAnalyzer::handleAllScheme(const QVector<WorkFlowTableData> &schemeVector)
{
    //构建table_information记录
    QString jsonConfig;
    if(hApp->m_setter->sysValue("machine","type").toString() == GL01)
    {
        jsonConfig = R"({
          "navagation_consume_info": {
            "table1": [
              "装载堆栈吸头",
              "装载台面吸头",
              "装载原始管位",
              "装载96孔板位",
              "装载48孔板位",
              "装载废料模块"
            ],
            "table3": [
              "装载堆栈吸头",
              "装载台面吸头",
              "装载96孔板位",
              "装载48孔板位",
              "装载废料模块"
            ],
            "running_time": {
              "table1": "03:00:00",
              "table3": "02:00:00",
              "workflow": "04:00:00"
            }
          }
        })";
    }
    else if(hApp->m_setter->sysValue("machine", "type").toString() == GL_Lite)
    {
        jsonConfig = R"({
          "navagation_consume_info": {
            "table1": [
              "装载堆栈吸头",
              "装载第一列",
              "装载第二列",
              "装载第三列",
              "装载第四列",
              "装载第五列"
            ],
            "running_time": {
              "table1": "03:00:00",
              "workflow": "04:00:00"
            }
          }
        })";
    }

    for(const WorkFlowTableData &vector : schemeVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(WORKFLOWTABLE, WORKFLOWTABLECOLNAME, vector.subCName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("方案", vector.subCName);

            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleScheme(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT，同时新建一条table_information记录
            if(!DBManager::instance()->insertSingleScheme(vector) || !DBManager::instance()->insertSingleRecordToTableInformation(vector.subCName, jsonConfig))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);

        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

//检查重名并上传载架、台面
bool JsonDataAnalyzer::handleAllTable(const QVector<ProcessTableData> &tableVector, const QVector<CarrierTableData> &carrierVector)
{
    for(ProcessTableData vector : tableVector)
    {
        //获取该台面对应的载架
        CarrierTableData currentCarrier;
        for(const CarrierTableData &carrier : carrierVector)
        {
            if(carrier.configName == vector.configName)
            {
                currentCarrier = carrier;
            }
        }

        //检查台面重名
        CheckResult isDuplicate = checkDuplication(PROCESSTABLE, PROCESSTABLECOLNAME, vector.configName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("台面", vector.configName);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleCarrier(currentCarrier) || !DBManager::instance()->updateSingleTable(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleCarrier(currentCarrier))
            {
                return false;
            }
            else
            {
                //获取载架id
                int id = DBManager::instance()->getSingleCarrierIdByName(vector.configName);
                if(id != -1)
                {
                    vector.carrierTable = id;
                }
            }

            if(!DBManager::instance()->insertSingleTable(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

void JsonDataAnalyzer::handleDuplication(const QString &stage, const QString &checkName)
{
    if(m_overWriteAll)
    {
        return;
    }

    m_mutex.lock();
    m_pauseThread = true;
    Q_EMIT hApp->m_sigmanager->sendDuplicateName(stage, checkName);
    while(m_pauseThread)
    {
        //等待用户选择
        m_waitCondition.wait(&m_mutex);
    }
    m_mutex.unlock();
}

//检查重名并上传策略
bool JsonDataAnalyzer::handleAllStrategy(const SchemeAllMaterials &allStratrgy)
{
    //吸液策略
    if(!handleAspirateStrategy(allStratrgy.aspirateStrategyVector))
    {
        return false;
    }

    //喷液策略
    if(!handleSquirtStrategy(allStratrgy.squirtStrategyVector))
    {
        return false;
    }

    //吹打策略
    if(!handleBlowStrategy(allStratrgy.blowStrategyVector))
    {
        return false;
    }

    //补偿策略
    if(!handleCompensateStrategy(allStratrgy.compenStrategyVector))
    {
        return false;
    }

    //热封策略
    if(!handleHeatSealStrategy(allStratrgy.heatSealStrategyVector))
    {
        return false;
    }

    return true;
}

//吸液策略
bool JsonDataAnalyzer::handleAspirateStrategy(const QVector<AspirateStrategyTableData> &aspirateVector)
{
    for(const AspirateStrategyTableData &vector : aspirateVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(ASPIRATETABLE, STRATEGYCOLNAME, vector.strategyName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("吸液策略", vector.cname);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleAspirate(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleAspirate(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);

        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

//喷液策略
bool JsonDataAnalyzer::handleSquirtStrategy(const QVector<SquirtStrategyTableData> &squirtVector)
{
    for(const SquirtStrategyTableData &vector : squirtVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(SQUIRTTABLE, STRATEGYCOLNAME, vector.strategyName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("喷液策略", vector.cname);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleSquirt(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleSquirt(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

//吹打策略
bool JsonDataAnalyzer::handleBlowStrategy(const QVector<BlowStrategyTableData> &blowVector)
{
    for(const BlowStrategyTableData &vector : blowVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(BLOWTABLE, STRATEGYCOLNAME, vector.strategyName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("吹打策略", vector.cname);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleBlow(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleBlow(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

//补偿策略
bool JsonDataAnalyzer::handleCompensateStrategy(const QVector<MateriaTableData> &compensateVector)
{
    for(const MateriaTableData &vector : compensateVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(MATERIALTABLE, MATERIALTABLECOLNAME, vector.materialKbName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("补偿策略", vector.cname);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleCompensate(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleCompensate(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

bool JsonDataAnalyzer::handleHeatSealStrategy(const QVector<HeatSealTableData> &heatSealVector)
{
    for(const HeatSealTableData &data : heatSealVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(HEATSEALTABLE, STRATEGYCOLNAME, data.strategyName);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("热封策略", data.cname);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSingleHeatSeal(data))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSingleHeatSeal(data))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

//检查重名并上传pcr
bool JsonDataAnalyzer::handleAllPCR(const QVector<PCRTableData> &pcrVector)
{
    for(const PCRTableData &vector : pcrVector)
    {
        //检查重名
        CheckResult isDuplicate = checkDuplication(PCRTABLE, PCRTABLECOLNAME, vector.name);

        if(isDuplicate == DuplicateExists)
        {
            //重名提示用户并返回用户选择
            handleDuplication("PCR策略", vector.name);
            //用户取消导入 || 导入失败 则返回false
            if(m_cancelled || !DBManager::instance()->updateSinglePCR(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == NoDuplication)
        {
            //未重名则INSERT
            if(!DBManager::instance()->insertSinglePCR(vector))
            {
                return false;
            }
        }
        else if(isDuplicate == QueryError)
        {
            return false;
        }

        QThread::sleep(1);
        if(m_cancelled)
        {
            return false;
        }
    }
    return true;
}

CheckResult JsonDataAnalyzer::checkDuplication(const QString &tableName, const QString &colName, const QString &checkName)
{
    return DBManager::instance()->checkForDuplicate(tableName, colName, checkName);
}

//重名时点击全部覆盖/仅覆盖当前
void JsonDataAnalyzer::resumeThread(bool isOverWriteAll)
{
    m_mutex.lock();
    m_overWriteAll = isOverWriteAll;
    m_pauseThread = false;
    m_waitCondition.wakeOne();
    m_mutex.unlock();
}

//重名时点击取消
void JsonDataAnalyzer::cancelImport()
{
    m_mutex.lock();
    m_cancelled = true;
    m_pauseThread = false;
    m_waitCondition.wakeOne();
    m_mutex.unlock();
}

//点击撤销所有提交
void JsonDataAnalyzer::onCancelImport()
{
    m_cancelled = true;
}

void JsonDataAnalyzer::onOpenDataBase()
{
    DBManager::instance()->connectDataBase();
}

void JsonDataAnalyzer::onCloseDataBase()
{

    DBManager::instance()->closeDataBase();
}


QVector<ChamberItem> JsonDataAnalyzer::parseCarrierTableJson(const QString &jsonPath)
{
    QVector<ChamberItem> result;
    QString config;
    QFile file(jsonPath);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        config = file.readAll();
        file.close();
    }
    else {
        qDebug() << "载架配置文件打开失败！请检查路径：" << jsonPath;
        return result;
    }

    QJsonDocument jsonDocument = QJsonDocument::fromJson(config.toUtf8());
    if (jsonDocument.isNull()) {
        qWarning() << "Failed to parse JSON.";

    }

    QJsonObject jsonObject = jsonDocument.object();
    if (jsonObject.isEmpty()) {
        qWarning() << "JSON object is empty.";
        return result;
    }

    //解析tag
    QJsonObject uiObject = jsonObject["ui"].toObject();
    QJsonArray tagArray = uiObject["tag"].toArray();
    for (const QJsonValue &tagValue : tagArray) {
        QJsonObject tagObject = tagValue.toObject();

        ChamberItem chamberItem;
        chamberItem.chamberName = tagObject["key"].toString();
        chamberItem.row = tagObject["row"].toInt();
        chamberItem.col = tagObject["col"].toInt();

        result.append(chamberItem);
    }

    //解析tagLayout
    QJsonArray tagLayoutArray = jsonObject["tagLayout"].toArray();

    for (const QJsonValue &layoutValue : tagLayoutArray) {
        QJsonObject layoutObject = layoutValue.toObject();

        QString key = layoutObject["key"].toString();
        QJsonArray layoutItems = layoutObject["layout"].toArray();

        for (ChamberItem &chamberItem : result) {
            if (chamberItem.chamberName == key) {
                for (const QJsonValue &layoutItemValue : layoutItems) {
                    QJsonObject layoutItemObject = layoutItemValue.toObject();

                    //有children
                    if(layoutItemObject.contains("children")) {
                        QJsonArray childrenArray = layoutItemObject["children"].toArray();
                        CarrierItem item;
                        for (const QJsonValue &childValue : childrenArray) {
                            QJsonObject childObject = childValue.toObject();
                            QString type = childObject["type"].toString();
                            QString key = childObject["key"].toString();
                            QString consumableKey = childObject["consumableKey"].toString();
                            //默认载架占用一行
                            int row = 1;
                            if(childObject.contains("rect")) {
                                QJsonObject rectObject = childObject["rect"].toObject();
                                if(rectObject.contains("span")) {
                                    QJsonObject spanObject = rectObject["span"].toObject();
                                    row = spanObject["row"].toInt();
                                }
                            }
                            Carrier c;
                            c.key = key;
                            c.type = type;
                            c.consumableKey = consumableKey;
                            item.row = row;
                            item.Carriers.append(c);
                        }
                        chamberItem.CarrierItems.append(item);
                    } else {
                        //无children
                        QString type = layoutItemObject["type"].toString();
                        QString key = layoutItemObject["key"].toString();
                        QString consumableKey = layoutItemObject["consumableKey"].toString();
                        //默认载架占用一行
                        int row = 1;
                        if(layoutItemObject.contains("rect")) {
                            QJsonObject rectObject = layoutItemObject["rect"].toObject();
                            if(rectObject.contains("span")) {
                                QJsonObject spanObject = rectObject["span"].toObject();
                                row = spanObject["row"].toInt();
                            }
                        }
                        Carrier c;
                        c.key = key;
                        c.type = type;
                        c.consumableKey = consumableKey;
                        CarrierItem item;
                        item.row = row;
                        item.Carriers.append(c);

                        chamberItem.CarrierItems.append(item);
                    }
                }
            }
        }
    }
    return result;
}

//解析上位机参数
QVector<GlobalData::Node> JsonDataAnalyzer::parseUpperWorkFlowConfig(const QByteArray& jsonData)
{
    QVector<GlobalData::Node> result;

    QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonData);
    if (jsonDocument.isNull())
    {
        qWarning() << "Failed to parse JSON.";
        return result;
    }

    QJsonObject jsonObject = jsonDocument.object();
    if(jsonObject.isEmpty())
    {
        qWarning() << "JSON object is empty.";
        return result;
    }

    QJsonArray nodeItemArray = jsonObject["currentNodeContentData"].toArray();

    for(const QJsonValue &nodeItemValue : nodeItemArray)
    {
        QJsonObject nodeItemObject = nodeItemValue.toObject();

        QString nodeType;
        QString label;
        QString key;
        QString nodeKey;

        if(nodeItemObject.contains("label"))
        {
            QJsonValue labelValue = nodeItemObject["label"];
            if(labelValue.isObject())
            {
                QJsonObject labelObject = labelValue.toObject();
                if(labelObject.contains("zh-CN"))
                {
                    label = labelObject["zh-CN"].toString();
                }
            }
            else if (labelValue.isString())
            {
                label = labelValue.toString();
            }
        }
        if(nodeItemObject.contains("key"))
        {
            key = nodeItemObject["key"].toString();
        }
        if(nodeItemObject.contains("nodeType"))
        {
            nodeType = nodeItemObject["nodeType"].toString();
        }

        GlobalData::Node node;
        node.label = label;
        node.key = key;
        node.nodeType = nodeType;

        //若为组合节点
        if(nodeType == "group" && nodeItemObject.contains("groupData"))
        {
            QJsonArray groupDataArray = nodeItemObject["groupData"].toArray();

            for(const QJsonValue &groupDataItemValue : groupDataArray)
            {
                QJsonObject groupDataItemObject = groupDataItemValue.toObject();
                QString sub_nodeType;
                QString sub_label;
                QString sub_key;
                QString sub_nodeKey;

                if(groupDataItemObject.contains("nodeType"))
                {
                    sub_nodeType = groupDataItemObject["nodeType"].toString();
                }
                if(groupDataItemObject.contains("nodeKey"))
                {
                    sub_nodeKey = groupDataItemObject["nodeKey"].toString();
                }
                if(groupDataItemObject.contains("label"))
                {
                    sub_label = groupDataItemObject["label"].toString();
                }
                if(groupDataItemObject.contains("key"))
                {
                    sub_key = groupDataItemObject["key"].toString();
                }

                GlobalData::Node sub_node;
                sub_node.label = sub_label;
                sub_node.key = sub_key;
                sub_node.nodeType = sub_nodeType;
                sub_node.nodeKey = sub_nodeKey;

                //分支节点
                if(groupDataItemObject.contains("sideCar"))
                {
                    QJsonObject sideCarObj = groupDataItemObject["sideCar"].toObject();

                    if(sideCarObj.contains("sideCarData"))
                    {
                        QJsonArray sideCarDataArray = sideCarObj["sideCarData"].toArray();

                        for(const QJsonValue &sideCarDataArrayItem : sideCarDataArray)
                        {
                            QJsonObject sideCarDataArrayItemObject = sideCarDataArrayItem.toObject();

                            QString sub_side_nodeType;
                            QString sub_side_label;
                            QString sub_side_key;
                            QString sub_side_nodeKey;

                            if(sideCarDataArrayItemObject.contains("label"))
                            {
                                sub_side_label = sideCarDataArrayItemObject["label"].toString();
                            }
                            if(sideCarDataArrayItemObject.contains("key"))
                            {
                                sub_side_key = sideCarDataArrayItemObject["key"].toString();
                            }
                            if(sideCarDataArrayItemObject.contains("nodeType"))
                            {
                                sub_side_nodeType = sideCarDataArrayItemObject["nodeType"].toString();
                            }
                            if(sideCarDataArrayItemObject.contains("nodeKey"))
                            {
                                sub_side_nodeKey = sideCarDataArrayItemObject["nodeKey"].toString();
                            }

                            GlobalData::Node sub_side_node;
                            sub_side_node.label = sub_side_label;
                            sub_side_node.key = sub_side_key;
                            sub_side_node.nodeType = sub_side_nodeType;
                            sub_side_node.nodeKey = sub_side_nodeKey;

                            sub_node.sideCar.append(sub_side_node);
                        }
                    }
                }

                result.append(sub_node);
            }
        }
        else
        {
            if(nodeItemObject.contains("nodeKey"))
            {
                nodeKey = nodeItemObject["nodeKey"].toString();
            }

            //分支节点
            if(nodeItemObject.contains("sideCar"))
            {
                QJsonObject sideCarObj = nodeItemObject["sideCar"].toObject();

                if(sideCarObj.contains("sideCarData"))
                {
                    QJsonArray sideCarDataArray = sideCarObj["sideCarData"].toArray();

                    for(const QJsonValue &sideCarDataArrayItem : sideCarDataArray)
                    {
                        QJsonObject sideCarDataArrayItemObject = sideCarDataArrayItem.toObject();

                        QString side_nodeType;
                        QString side_label;
                        QString side_key;
                        QString side_nodeKey;

                        if(sideCarDataArrayItemObject.contains("label"))
                        {
                            side_label = sideCarDataArrayItemObject["label"].toString();
                        }
                        if(sideCarDataArrayItemObject.contains("key"))
                        {
                            side_key = sideCarDataArrayItemObject["key"].toString();
                        }
                        if(sideCarDataArrayItemObject.contains("nodeType"))
                        {
                            side_nodeType = sideCarDataArrayItemObject["nodeType"].toString();
                        }
                        if(sideCarDataArrayItemObject.contains("nodeKey"))
                        {
                            side_nodeKey = sideCarDataArrayItemObject["nodeKey"].toString();
                        }

                        GlobalData::Node side_node;
                        side_node.label = side_label;
                        side_node.key = side_key;
                        side_node.nodeType = side_nodeType;
                        side_node.nodeKey = side_nodeKey;

                        //若为组合节点
                        if(side_nodeType == "group" && sideCarDataArrayItemObject.contains("groupData"))
                        {
                            QJsonArray groupDataArray = sideCarDataArrayItemObject["groupData"].toArray();

                            for(const QJsonValue &groupDataItemValue : groupDataArray)
                            {
                                QJsonObject groupDataItemObject = groupDataItemValue.toObject();
                                QString side_sub_nodeType;
                                QString side_sub_label;
                                QString side_sub_key;
                                QString side_sub_nodeKey;

                                if(groupDataItemObject.contains("nodeType"))
                                {
                                    side_sub_nodeType = groupDataItemObject["nodeType"].toString();
                                }
                                if(groupDataItemObject.contains("nodeKey"))
                                {
                                    side_sub_nodeKey = groupDataItemObject["nodeKey"].toString();
                                }
                                if(groupDataItemObject.contains("label"))
                                {
                                    side_sub_label = groupDataItemObject["label"].toString();
                                }
                                if(groupDataItemObject.contains("key"))
                                {
                                    side_sub_key = groupDataItemObject["key"].toString();
                                }

                                GlobalData::Node side_sub_node;
                                side_sub_node.label = side_sub_label;
                                side_sub_node.key = side_sub_key;
                                side_sub_node.nodeType = side_sub_nodeType;
                                side_sub_node.nodeKey = side_sub_nodeKey;

                                node.sideCar.append(side_sub_node);
                            }
                        }

                        node.sideCar.append(side_node);
                    }
                }
            }

            node.nodeKey = nodeKey;
            result.append(node);
        }
    }

    return result;
}

//解析上位机台面json中的耗材、试剂、堆栈Tip头盒数
void JsonDataAnalyzer::parseConsume(const QByteArray &jsonData, QMap<int, Consume> &mapConsumeTable, QMap<int, TipStatus> &cavity1TipNum, QMap<int, TipStatus> &cavity3TipNum)
{
    QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonData);
    if (jsonDocument.isNull())
    {
        qWarning() << "Failed to parse JSON.";

    }

    QJsonObject jsonObject = jsonDocument.object();
    if (jsonObject.isEmpty())
    {
        qWarning() << "JSON object is empty.";
        return;
    }

    //解析tagLayout
    QJsonArray tagLayoutArray = jsonObject["tagLayout"].toArray();
    for (const QJsonValue &layoutValue : tagLayoutArray)
    {
        QJsonObject layoutObject = layoutValue.toObject();

        QJsonArray layoutItems = layoutObject["layout"].toArray();

        for (const QJsonValue &layoutItemValue : layoutItems)
        {
            QJsonObject layoutItemObject = layoutItemValue.toObject();

            //有children
            if(layoutItemObject.contains("children"))
            {
                QJsonArray childrenArray = layoutItemObject["children"].toArray();
                CarrierItem item;
                for (const QJsonValue &childValue : childrenArray)
                {
                    QJsonObject childObject = childValue.toObject();
                    QString key = childObject["key"].toString();
                    QString consumableKey = extractParts(childObject["consumableKey"].toString());
                    QString type = childObject["type"].toString();
                    QVector<Stock> materials;
                    QVector<WorkStation> workStations;
                    int col = 0;
                    int row = 0;
                    int liquidRatio = 0;
                    int num = 0;

                    if(childObject.contains("data"))
                    {
                        QJsonObject dataObject = childObject["data"].toObject();
                        if(dataObject.contains("col"))
                            col = dataObject["col"].toInt();
                        if(dataObject.contains("row"))
                            row = dataObject["row"].toInt();
                        if(dataObject.contains("liquidRatio"))
                            liquidRatio = dataObject["liquidRatio"].toInt();
                        if(dataObject.contains("num"))
                            num = dataObject["num"].toInt();

                        //解析试剂
                        if(dataObject.contains("liquids"))
                        {
                            QJsonArray liquidsArray = dataObject["liquids"].toArray();

                            //解析每种试剂
                            for(const auto& liquid : liquidsArray)
                            {
                                QJsonObject liquidObject = liquid.toObject();

                                //解析液体基本属性
                                QString liquidName = liquidObject["label"].toString();
                                QString liquidColor = liquidObject["color"].toString();
                                int firstHoleIndex = liquidObject["firstHoleIndex"].toInt();
                                int volume = liquidObject["volume"].toInt();
                                QVector<Point> places;

                                //解析液体孔位
                                if(liquidObject.contains("data"))
                                {
                                    QJsonArray placeArray = liquidObject["data"].toArray();
                                    for(const auto& place : placeArray)
                                    {
                                        QJsonObject placeObject = place.toObject();
                                        Point point;
                                        point.col = placeObject["col"].toInt();
                                        point.row = placeObject["row"].toInt();
                                        places.append(point);
                                    }
                                }
                                Stock stock;
                                stock.name = liquidName;
                                stock.color = liquidColor;
                                stock.volume = volume;
                                stock.ratio = liquidRatio;
                                stock.firstHoleIndex = firstHoleIndex;
                                stock.places = places;

                                materials.append(stock);
                            }
                        }

                        //解析原始管子耗材
                        if(dataObject.contains("workStations"))
                        {
                            QJsonArray stationArray = dataObject["workStations"].toArray();
                            for(const auto& station : stationArray)
                            {
                                QJsonObject stationObject = station.toObject();
                                QString shelfType = stationObject["shelfType"].toString();
                                int pointRow = stationObject["row"].toInt();
                                int pointCol = stationObject["col"].toInt();

                                WorkStation workStation;
                                workStation.ConsumeName = shelfType;
                                workStation.row = pointRow;
                                workStation.col = pointCol;

                                workStations.append(workStation);
                            }
                        }
                    }

                    //记录载架上的耗材，对原始管冷存位特殊处理
                    GlobalData::EnumPosType pos;
                    if(key == "原始管冷存位")
                    {
                        pos = GlobalData::PT_CAV1_ORIGIN_TUBE_COLD_GEN;
                        consumableKey = "原始管冷存位";
                    }
                    else
                    {
                        pos = ConvertDataToFrame::convertToBoardNameEnum(key);
                    }
                    Consume consume;
                    consume.ConsumeName = consumableKey;
                    consume.ConsumeType = type;
                    consume.row = row;
                    consume.col = col;
                    consume.materials = materials;
                    consume.num = num;
                    consume.workStations = workStations;
                    mapConsumeTable.insert(pos, consume);
                }
            }
            else
            {
                //无children
                QString key = layoutItemObject["key"].toString();
                QString consumableKey = extractParts(layoutItemObject["consumableKey"].toString());
                QString type = layoutItemObject["type"].toString();
                QVector<Stock> materials;
                int col = 0;
                int row = 0;
                int liquidRatio = 0;
                int num = 0;

                if(layoutItemObject.contains("data"))
                {
                    QJsonObject dataObject = layoutItemObject["data"].toObject();
                    if(dataObject.contains("col"))
                        col = dataObject["col"].toInt();
                    if(dataObject.contains("row"))
                        row = dataObject["row"].toInt();
                    if(dataObject.contains("liquidRatio"))
                        liquidRatio = dataObject["liquidRatio"].toInt();
                    if(dataObject.contains("num"))
                        num = dataObject["num"].toInt();

                    //解析每一种试剂
                    if(dataObject.contains("liquids"))
                    {
                        QJsonArray liquidsArray = dataObject["liquids"].toArray();
                        for(const auto& liquid : liquidsArray)
                        {
                            QJsonObject liquidObject = liquid.toObject();

                            //解析液体基本属性
                            QString liquidName = liquidObject["label"].toString();
                            QString liquidColor = liquidObject["color"].toString();
                            int firstHoleIndex = liquidObject["firstHoleIndex"].toInt();
                            int volume = liquidObject["volume"].toInt();
                            QVector<Point> places;

                            //解析液体孔位
                            if(liquidObject.contains("data"))
                            {
                                QJsonArray placeArray = liquidObject["data"].toArray();
                                for(const auto& place : placeArray)
                                {
                                    QJsonObject placeObject = place.toObject();
                                    Point point;
                                    point.col = placeObject["col"].toInt();
                                    point.row = placeObject["row"].toInt();
                                    places.append(point);
                                }
                            }
                            Stock stock;
                            stock.name = liquidName;
                            stock.color = liquidColor;
                            stock.volume = volume;
                            stock.ratio = liquidRatio;
                            stock.firstHoleIndex = firstHoleIndex;
                            stock.places = places;

                            materials.append(stock);
                        }
                    }
                }
                //记录载架上的耗材
                GlobalData::EnumPosType pos = ConvertDataToFrame::convertToBoardNameEnum(key);
                Consume consume;
                consume.ConsumeName = consumableKey;
                consume.ConsumeType = type;
                consume.row = row;
                consume.col = col;
                consume.materials = materials;
                consume.num = num;
                mapConsumeTable.insert(pos, consume);
            }
        }
    }

    //解析stackLayout
    QJsonArray stackLayoutArray = jsonObject["stackLayout"].toArray();

    for(const QJsonValue &stackItemValue : stackLayoutArray)
    {
        QMap<int, TipStatus> cavityTipNum;

        QJsonObject stackItemObject = stackItemValue.toObject();
        QString chamber = stackItemObject["key"].toString();

        QJsonArray chamberValue = stackItemObject["stacks"].toArray();

        int count = 1;
        for(const QJsonValue &chamberItemValue : chamberValue)
        {
            TipStatus tipStatus;
            QJsonObject chamberItemObject = chamberItemValue.toObject();

            if(!chamberItemObject.contains("num") || !chamberItemObject.contains("value"))
            {
                //该通道未放置Tip盒，跳过
                count++;
                continue;
            }

            tipStatus.tipType = DBManager::instance()->getTipCapacityByName(chamberItemObject["value"].toString());
            tipStatus.tipCapacity = chamberItemObject["num"].toInt();
            tipStatus.channel = count++;
            cavityTipNum.insert(tipStatus.channel, tipStatus);
        }

        if(chamber == "chamer 1")
            cavity1TipNum = cavityTipNum;
        else if(chamber == "chamer 3")
            cavity3TipNum = cavityTipNum;
    }
}

//解析台面名称
QString JsonDataAnalyzer::parseConfig(const QString &jsonConfig)
{
    QString tableConfigName;
    // 将JSON字符串转换为QJsonDocument
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonConfig.toUtf8());
    // 检查JSON是否有效
    if (!jsonDoc.isNull()) {
        // 将QJsonDocument转换为QJsonObject
        QJsonObject jsonObj = jsonDoc.object();

        // 检查是否包含"config"字段，并且该字段是一个数组
        if (jsonObj.contains("config") && jsonObj["config"].isArray()) {
            // 获取"config"字段的值，即QJsonArray
            QJsonArray configArray = jsonObj["config"].toArray();

            // 遍历configArray中的每个对象
            for (int i = 0; i < configArray.size(); ++i) {
                // 获取当前对象，即QJsonObject
                QJsonObject configObj = configArray[i].toObject();

                // 检查对象是否包含所需字段
                if (configObj.contains("table_config_name")) {
                    // 获取table_config_name字段的值
                    tableConfigName  = configObj["table_config_name"].toString();
                }
            }
        }
    }
    return tableConfigName;
}

//解析table_information
WorkflowSysParam JsonDataAnalyzer::parseWorkflowSysParam(const QString &jsonData)
{
    WorkflowSysParam config;

    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData.toUtf8());
    if (!jsonDoc.isObject()) {
        qWarning() << "Invalid JSON document";
        return config;
    }

    QJsonObject jsonObj = jsonDoc.object();
    QJsonObject consumeObj = jsonObj["navagation_consume_info"].toObject();

    //解析腔室一引导页面
    if (consumeObj.contains("table1") && consumeObj["table1"].isArray()) {
        QJsonArray table1Array = consumeObj["table1"].toArray();
        for (const QJsonValue &val : table1Array)
            config.table1NavagationName << val.toString();
    }

    //解析腔室三引导页面
    if (consumeObj.contains("table3") && consumeObj["table3"].isArray()) {
        QJsonArray table3Array = consumeObj["table3"].toArray();
        for (const QJsonValue &val : table3Array)
            config.table3NavagationName << val.toString();
    }

    //解析运行时间
    if (consumeObj.contains("running_time") && consumeObj["running_time"].isObject()) {
        QJsonObject tipNumObj = consumeObj["running_time"].toObject();
        config.cavityRunningTime1 = tipNumObj["table1"].toString();
        config.cavityRunningTime3 = tipNumObj["table3"].toString();
        config.flowRunningTime = tipNumObj["workflow"].toString();
    }

    return config;
}

//解析标志节点
QStringList JsonDataAnalyzer::parseSignNode(const QByteArray &jsonData)
{
    QStringList result;   //许多个节点
    QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonData);
    if (jsonDocument.isNull()) {
        qWarning() << "Failed to parse JSON.";
        return result;
    }

    QJsonObject jsonObject = jsonDocument.object();
    if (jsonObject.isEmpty()) {
        qWarning() << "JSON object is empty.";
        return result;
    }

    QJsonArray nodeItemArray = jsonObject["currentNodeContentData"].toArray();
    for(const QJsonValue &nodeItemValue : nodeItemArray)
    {
        QJsonObject nodeItemObject = nodeItemValue.toObject();

        QString nodeType;
        QString nodeLabel;

        if(nodeItemObject.contains("nodeType"))
            nodeType = nodeItemObject["nodeType"].toString();
        if(nodeItemObject.contains("label"))
            nodeLabel = nodeItemObject["label"].toString();

        if(nodeType == "sign")
            result.append(nodeLabel);
    }
    return result;
}

QString JsonDataAnalyzer::extractParts(const QString &consumeName)
{
    QStringList parts = consumeName.split("-");

    if (parts.size() >= 3)
    {
        return parts[0] + "-" + parts[2];
    }
    else
    {
        return consumeName;
    }
}
