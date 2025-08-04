#include "dbmanager.h"

#include <QStandardPaths>
#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <application.h>
#include <QSqlRecord>
#include <QSqlDriver>

const QString DATABASE_NAME = "database-building.db3";

DBManager *DBManager::m_dbManager =  nullptr;

DBManager::DBManager(QObject *parent) : QObject(parent)
{
    m_dbPath = QApplication::applicationDirPath() + "/hcsci/" + DATABASE_NAME;
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(m_dbPath);
}

DBManager::~DBManager()
{

}

DBManager* DBManager::instance()
{
    if(nullptr == m_dbManager)
    {
        m_dbManager = new DBManager();
    }

   return m_dbManager;
}

QSqlDatabase DBManager::getDataBaseForCurrentThread()
{
    QString connectionName = QString("DBConnection_%1").arg((quintptr)QThread::currentThreadId());

    if(!QSqlDatabase::contains(connectionName))
    {
        QSqlDatabase db =  QSqlDatabase::addDatabase("QPSQL", connectionName);
        db.setConnectOptions("connect_timeout=3");
        db.setHostName(hApp->m_setter->sysValue("sys", "dbhost").toString());
        db.setPort(hApp->m_setter->sysValue("sys", "dbport").toUInt());
        db.setDatabaseName(hApp->m_setter->sysValue("sys", "dbname").toString());
        db.setUserName(hApp->m_setter->sysValue("sys", "dbuser").toString());
        db.setPassword(hApp->m_setter->sysValue("sys", "dbpwd").toString());
        return db;
    }

    return QSqlDatabase::database(connectionName);
}

bool DBManager::connectDataBase()
{
    int count = 1;
    QSqlDatabase db = getDataBaseForCurrentThread();

    while(count <= 5)
    {
        if(!db.open())
        {
             qDebug() << db.lastError();
             QString str = QString("数据库打开失败，正在重连第%1次").arg(count);
             qDebug() << str;
             count++;
        }
        else
        {
            qDebug() << "数据库打开成功" << QString("DBConnection_%1").arg((quintptr)QThread::currentThreadId());
            return true;
        }
        QThread::sleep(4);
    }
    return false;
}

bool DBManager::closeDataBase()
{
    QString connectionName = QString("DBConnection_%1").arg((quintptr)QThread::currentThreadId());
    if(QSqlDatabase::contains(connectionName))
    {
        QSqlDatabase db = QSqlDatabase::database(connectionName);
        db.close();
        QSqlDatabase::removeDatabase(connectionName);
        return true;
    }
    return false;
}

QMap<QString,int> DBManager::listNode()
{
    QMap<QString,int> nodes;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str = QString("select * from workflow_node");
    if(query.exec(str))
    {
        while (query.next())
        {
            QString nodeCName=query.value(DBManager::node_c_name).toString();
            int id=query.value(DBManager::id).toInt();
            nodes.insert(nodeCName,id);
        }
    }
    else
    {
        qDebug() << query.lastError();
    }

    return nodes;
}

//未使用
QMap<QString, int> DBManager::listBoardName()
{
    QMap<QString,int> boardNames;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str=QString("select * from storage");
    if(query.exec(str))
    {
        while (query.next())
        {
            QString nodeCName=query.value(3).toString();
            int id=query.value(1).toInt();
            boardNames.insert(nodeCName,id);
        }
    }

    return boardNames;
}

QMap<QString, StorageInfo> DBManager::listBoardInfo()
{
    QMap<QString,StorageInfo> mapBoardInfo;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str=QString("select * from storage");
    if(query.exec(str))
    {
        while (query.next())
        {
            StorageInfo info;
            info.name=query.value(3).toString();
            info.storageId=query.value(1).toInt();
            info.tableId=query.value(0).toInt();
            mapBoardInfo.insert(info.name,info);
        }
    }

    return mapBoardInfo;
}

int DBManager::getLiquidVolum(QString boardName, int shelfCellNumber)
{
    int volume = -1;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str = QString("select stock.volume from stock, storage where storage.name = '%1' and stock.storage_id  = storage.storage_id and stock.shelf_cell_number = %2").arg(boardName).arg(shelfCellNumber);
    if(query.exec(str))
    {
        while (query.next())
        {
            volume=query.value(0).toInt();
        }
    }

    return volume;
}

QString DBManager::getConsumeTableJson(const QString& subName)
{
    QString tableJson;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str=QString("select carrier_table_config from table_information where sub_c_name = '%1'").arg(subName);
    if(query.exec(str))
    {
        while (query.next())
        {
            tableJson=query.value(0).toString();
        }
    }
    else
    {
        qDebug() << "未在table_information中找到" << subName;
    }

    return tableJson;
}

ProcessTableData DBManager::getTableJson(QString tableName)
{
    ProcessTableData ptConfig;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str=QString("select * from process_table_config where config_name = '%1'").arg(tableName);
    if(query.exec(str))
    {
        while (query.next())
        {
            ptConfig.configName = query.value(1).toString();
            ptConfig.ptConfig = query.value(2).toString();
            ptConfig.carrierTable = query.value(3).toInt();
            ptConfig.tableUiConfig = query.value(4).toString();
        }
    }

    return ptConfig;
}

QString DBManager::getMachineId()
{
    QString str;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT barcode FROM public.machine");

    if (!query.exec() || !query.next())
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
        return str;
    }

    str = query.value("barcode").toString();

    return str;
}

bool DBManager::setMachineId(QString id)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("UPDATE public.machine "
                  "SET barcode = :id ");
    query.bindValue(":id", id);

    if (!query.exec())
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
        return false;
    }

    return true;
}

QString DBManager::getMiddleVersion()
{
    QString str;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT version FROM public.machine");

    if (!query.exec() || !query.next())
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
        return str;
    }

    str = query.value(0).toString();

    return str;
}

QVector<DeviceVersion> DBManager::getDeviceVersion()
{
    QVector<DeviceVersion> deviceVersions;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    QString str = QString("SELECT cname, version, \"table\" FROM public.actuating_device");
    if(query.exec(str))
    {
        while (query.next())
        {
            DeviceVersion dv;
            dv.cname = query.value("cname").toString();
            dv.version = query.value("version").toString();
            dv.table = query.value("table").toString();
            deviceVersions.append(dv);
        }
    }
    else
    {
        qDebug() << query.lastError();
    }

    return deviceVersions;
}

//获取工作流程中文名
QStringList DBManager::getWorkFlowNames(QString machine, bool isChildNode)
{
    QStringList subCNames;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT sub_c_name FROM public.workflow_config WHERE is_child_node = ? AND is_machine = ?");
    query.addBindValue(isChildNode);
    query.addBindValue(machine);

    if (!query.exec())
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
        return subCNames;
    }

    while (query.next())
    {
        QString subCName = query.value(0).toString();
        subCNames.append(subCName);
    }

    return subCNames;
}


// 查询数据
QVector<WorkFlowTableData> DBManager::selectWorkflowConfigs()
{
    QVector<WorkFlowTableData> configs;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query("SELECT * FROM public.workflow_config",db);
    while (query.next())
    {
        WorkFlowTableData config;
        config.subName = query.value("sub_name").toString();
        config.subCName = query.value("sub_c_name").toString();
        config.subConfig = query.value("sub_config").toString();
        config.isConfig = query.value("is_config").toInt();
        config.subUi = query.value("sub_ui").toString();
        config.flux = query.value("flux").toInt();
        config.createTime = query.value("create_time").toDateTime();
        config.modifyTime = query.value("modify_time").toDateTime();
        config.description = query.value("description").toString();
        config.isChildNode = query.value("is_child_node").toBool();
        config.isMachine = query.value("is_machine").toString();

        configs.append(config);
    }

    return configs;
}

WorkFlowTableData DBManager::getWorkflowConfigBySubCName(const QString& subCName)
{
    WorkFlowTableData config;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT * FROM public.workflow_config WHERE sub_c_name = ?");
    query.addBindValue(subCName);

    if (!query.exec() || !query.next())
    {
        qDebug() << "Failed to fetch WorkflowConfig for sub_c_name:" << subCName;
        return config;
    }

    config.subName = query.value("sub_name").toString();
    config.subCName = query.value("sub_c_name").toString();
    config.subConfig = query.value("sub_config").toString();
    config.isConfig = query.value("is_config").toInt();
    config.subUi = query.value("sub_ui").toString();
    config.flux = query.value("flux").toInt();
    config.createTime = query.value("create_time").toDateTime();
    config.modifyTime = query.value("modify_time").toDateTime();
    config.description = query.value("description").toString();
    config.isChildNode = query.value("is_child_node").toBool();
    config.isMachine = query.value("is_machine").toString();

    return config;
}

SysParamConfiguration DBManager::getSysParam()
{
    SysParamConfiguration config;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query("SELECT config FROM machine_config",db);
    while (query.next())
    {
        QString configJson = query.value("config").toString();
        config = parseSysParamJson(configJson.toUtf8());
    }

    return config;
}

bool DBManager::saveSysParamConfiguration(const SysParamConfiguration &config)
{
    QString machineType = hApp->m_setter->sysValue("machine", "type").toString();


    QSqlDatabase db = getDataBaseForCurrentThread();
    QJsonObject jsonConfig;
    jsonConfig["filter"] = QJsonObject
    {
        {"replacementPeriod", config.filter.replacementPeriod},
        {"installationTime", config.filter.installationTime},
        {"totalUsageDuration", QJsonValue::fromVariant(QVariant::fromValue(config.filter.totalUsageDuration))}
    };

    jsonConfig["controlDuct"] = QJsonObject
    {
        {"enable", config.controlDuct.enable}
    };

    jsonConfig["soundAlert"] = QJsonObject
    {
        {"enable", config.soundAlert.enable}
    };

    jsonConfig["doorState"] = QJsonObject
    {
        {"openDoorMode", config.doorState.openDoorMode}
    };

    jsonConfig["shutdown"] = QJsonObject
    {
        {"ventilationDuration", config.shutdown.ventilationDuration},
        {"uvExposureDuration", config.shutdown.uvExposureDuration}
    };

    QJsonDocument jsonDoc(jsonConfig);
    QString configJson = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));

    QSqlQuery query(db);
    query.prepare("UPDATE public.machine_config "
                  "SET config = :config "
                  "WHERE machine_config_id = 1 AND machine_name = :machine_name");

    query.bindValue(":config", configJson);
    query.bindValue(":machine_name", machineType);

    if (!query.exec())
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
        return false;
    }

    return true;
}

SysParamConfiguration DBManager::parseSysParamJson(const QByteArray &jsonData)
{
    SysParamConfiguration config;

     QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
     if (!jsonDoc.isObject())
     {
         qWarning() << "Invalid JSON document";
         return config;
     }

     QJsonObject jsonObj = jsonDoc.object();

     // 解析 "filter" 字段
     if (jsonObj.contains("filter") && jsonObj["filter"].isObject())
     {
         QJsonObject filterObj = jsonObj["filter"].toObject();
         config.filter.replacementPeriod = filterObj["replacementPeriod"].toInt();
         config.filter.installationTime = filterObj["installationTime"].toString();
         config.filter.totalUsageDuration = filterObj["totalUsageDuration"].toString().toLong();
     }

     // 解析 "controlDuct" 字段
     if (jsonObj.contains("controlDuct") && jsonObj["controlDuct"].isObject())
     {
         QJsonObject soundAlertObj = jsonObj["controlDuct"].toObject();
         config.controlDuct.enable = soundAlertObj["enable"].toBool();
     }

     // 解析 "soundAlert" 字段
     if (jsonObj.contains("soundAlert") && jsonObj["soundAlert"].isObject())
     {
         QJsonObject soundAlertObj = jsonObj["soundAlert"].toObject();
         config.soundAlert.enable = soundAlertObj["enable"].toBool();
     }

     // 解析 "doorState" 字段
     if (jsonObj.contains("doorState") && jsonObj["doorState"].isObject())
     {
         QJsonObject lightControlObj = jsonObj["doorState"].toObject();
         config.doorState.openDoorMode = lightControlObj["openDoorMode"].toInt();
     }

     // 解析 "shutdown" 字段
     if (jsonObj.contains("shutdown") && jsonObj["shutdown"].isObject())
     {
         QJsonObject shutdownObj = jsonObj["shutdown"].toObject();
         config.shutdown.ventilationDuration = shutdownObj["ventilationDuration"].toInt();
         config.shutdown.uvExposureDuration = shutdownObj["uvExposureDuration"].toInt();
     }

     return config;
}

//获取流程参数（临时代码）
QString DBManager::getWorkflowSysParamBySubCName(const QString& subCName)
{
    QString config;

    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT * FROM public.table_information WHERE sub_c_name = ?");
    query.addBindValue(subCName);

    if (!query.exec() || !query.next()) {
        qDebug() << "Failed to fetch table_information for sub_c_name:" << subCName;
        return config;
    }

    config = query.value("config").toString();

    return config;
}

bool DBManager::exportPcrTemperature()
{
    // 获取导出路径和文件名
    QString defaultFileName = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh:mm:ss") + "_pcrtemperature.csv";
    QString folderPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation) + "/PCR温度表/";
    QString filePath = folderPath + defaultFileName;

    // 创建文件夹
    QDir folderDir(folderPath);
    if(!folderDir.exists())
    {
        folderDir.mkpath(folderPath);
    }

    //删除七天前的记录
    QDateTime currentTime = QDateTime::currentDateTime();
    QDateTime cutoffTime = currentTime.addDays(-7);         // 七天前的日期
    QStringList files = folderDir.entryList(QDir::Files);
    foreach (const QString &file, files)
    {
        QString filePath = folderDir.absoluteFilePath(file);
        QFileInfo fileInfo(filePath);
        QDateTime fileModifiedTime = fileInfo.lastModified();

        if (fileModifiedTime <= cutoffTime)
        {
            QFile::remove(filePath);
            qDebug() << "Deleted file: " << filePath;
        }
    }

    // 执行查询获取表数据
    QSqlDatabase db = getDataBaseForCurrentThread();
    if (!db.open())
    {
        qDebug() << db.lastError();
        return false;
    }

    QSqlQuery query(db);
    QString str = QString("SELECT * FROM pcr_temperature");
    if (!query.exec(str))
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
        return false;
    }

    if (!filePath.isEmpty())
    {
        QFile file(filePath);
        bool ret = file.open(QFile::WriteOnly | QFile::Text);
        if (ret)
        {
            QTextStream out(&file);
            out.setCodec("UTF-8"); // 设置文本编码为UTF-8

            // 写入CSV头部
            QSqlRecord record = query.record();
            int columnCount = record.count();
            for (int i = 0; i < columnCount; ++i)
            {
                out << record.fieldName(i);
                if (i < columnCount - 1)
                {
                    out << ",";
                }
                else
                {
                    out << endl;
                }
            }

            // 写入数据行
            while (query.next())
            {
                for (int i = 0; i < columnCount; ++i)
                {
                    out << query.value(i).toString();
                    if (i < columnCount - 1)
                    {
                        out << ",";
                    }
                    else
                    {
                        out << endl;
                    }
                }
            }
            file.close();
        }
        else
        {
            return false;
        }
    }
    return true;
}

bool DBManager::updateMiddlePcrWorkFlow(QString name, QString config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("UPDATE public.pcr_config "
                  "SET scheme = :config "
                  "WHERE name = :name");
    query.bindValue(":config", config);
    query.bindValue(":name", name);

    if (!query.exec())
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
        return false;
    }

    return true;
}

//获取补偿策略
QMap<QString, QJsonObject> DBManager::getMaterials(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.material_kb WHERE material_kb_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["k_value"] = query.value("k_value").toInt();
            obj["b_value"] = query.value("b_value").toInt();
            obj["material"] = query.value("material").toString();
            obj["material_kb_name"] = query.value("material_kb_name").toString();
            obj["c_name"] = query.value("c_name").toString();

            map.insert(query.value("material_kb_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取吸液策略
QMap<QString, QJsonObject> DBManager::getAspirateStrategy(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.dp_strategy_aspirate WHERE strategy_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["pre_aspirate_volume"] = query.value("pre_aspirate_volume").toInt();
            obj["aspirate_compensate_volume"] = query.value("aspirate_compensate_volume").toInt();
            obj["first_volume_ratio"] = query.value("first_volume_ratio").toInt();
            obj["second_volume_ratio"] = query.value("second_volume_ratio").toInt();
            obj["aspirate_speed_1"] = query.value("aspirate_speed_1").toInt();
            obj["aspirate_speed_2"] = query.value("aspirate_speed_2").toInt();
            obj["aspirate_wait_time"] = query.value("aspirate_wait_time").toInt();
            obj["underliquid_wait_time"] = query.value("underliquid_wait_time").toInt();
            obj["squirt_trim_volume"] = query.value("squirt_trim_volume").toInt();
            obj["squirt_trim_speed"] = query.value("squirt_trim_speed").toInt();
            obj["leave_liquid_z_speed"] = query.value("leave_liquid_z_speed").toInt();
            obj["leave_liquid_z_position"] = query.value("leave_liquid_z_position").toInt();
            obj["post_aspirate_speed"] = query.value("post_aspirate_speed").toInt();
            obj["post_aspirate_volume"] = query.value("post_aspirate_volume").toInt();
            obj["strategy_name"] = query.value("strategy_name").toString();
            obj["transferpette_config_id"] = query.value("transferpette_config_id").toInt();
            obj["aspirate_squirt_wait_time"] = query.value("aspirate_squirt_wait_time").toInt();
            obj["c_name"] = query.value("c_name").toString();

            map.insert(query.value("strategy_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取喷液策略
QMap<QString, QJsonObject> DBManager::getSquirtStrategy(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.dp_strategy_squirt WHERE strategy_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["strategy_name"] = query.value("strategy_name").toString();
            obj["first_volume_ratio"] = query.value("first_volume_ratio").toInt();
            obj["squirt_speed_1"] = query.value("squirt_speed_1").toInt();
            obj["second_volume_ratio"] = query.value("second_volume_ratio").toInt();
            obj["squirt_compensate_volume"] = query.value("squirt_compensate_volume").toInt();
            obj["squirt_speed_2"] = query.value("squirt_speed_2").toInt();
            obj["second_wait_time"] = query.value("second_wait_time").toInt();
            obj["first_wait_time"] = query.value("first_wait_time").toInt();
            obj["leave_liquid_z_position"] = query.value("leave_liquid_z_position").toInt();
            obj["leave_liquid_z_speed"] = query.value("leave_liquid_z_speed").toInt();
            obj["post_aspirate_volume"] = query.value("post_aspirate_volume").toInt();
            obj["post_aspirate_speed"] = query.value("post_aspirate_speed").toInt();
            obj["transferpette_config_id"] = query.value("transferpette_config_id").toInt();
            obj["c_name"] = query.value("c_name").toString();

            map.insert(query.value("strategy_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取吹打策略
QMap<QString, QJsonObject> DBManager::getBlowStrategy(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.dp_strategy_blow WHERE strategy_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["strategy_name"] = query.value("strategy_name").toString();
            obj["first_aspirate_ratio_1"] = query.value("first_aspirate_ratio_1").toInt();
            obj["first_aspirate_speed_1"] = query.value("first_aspirate_speed_1").toInt();
            obj["first_aspirate_ratio_2"] = query.value("first_aspirate_ratio_2").toInt();
            obj["first_aspirate_speed_2"] = query.value("first_aspirate_speed_2").toInt();
            obj["first_aspirate_wait_1"] = query.value("first_aspirate_wait_1").toInt();
            obj["first_aspirate_wait_2"] = query.value("first_aspirate_wait_2").toInt();
            obj["blow_ratio"] = query.value("blow_ratio").toInt();
            obj["blow_speed"] = query.value("blow_speed").toInt();
            obj["last_squirt_compensate_volume"] = query.value("last_squirt_compensate_volume").toInt();
            obj["last_squirt_ratio_1"] = query.value("last_squirt_ratio_1").toInt();
            obj["last_squirt_speed_1"] = query.value("last_squirt_speed_1").toInt();
            obj["leave_liquid_z_position"] = query.value("leave_liquid_z_position").toInt();
            obj["leave_liquid_z_speed"] = query.value("leave_liquid_z_speed").toInt();
            obj["post_aspirate_volume"] = query.value("post_aspirate_volume").toInt();
            obj["post_aspirate_speed"] = query.value("post_aspirate_speed").toInt();
            obj["last_squirt_ratio_2"] = query.value("last_squirt_ratio_2").toInt();
            obj["last_squirt_wait_1"] = query.value("last_squirt_wait_1").toInt();
            obj["pre_aspirate_volume"] = query.value("pre_aspirate_volume").toInt();
            obj["transferpette_config_id"] = query.value("transferpette_config_id").toInt();
            obj["last_squirt_wait_2"] = query.value("last_squirt_wait_2").toInt();
            obj["last_squirt_speed_2"] = query.value("last_squirt_speed_2").toInt();
            obj["c_name"] = query.value("c_name").toString();

            map.insert(query.value("strategy_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取PCR策略
PCRTableData DBManager::getPCRStrategy(QString name)
{
    PCRTableData pcrData;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare("SELECT * FROM public.pcr_config WHERE name = ?");
    query.addBindValue(name);

    if (query.exec())
    {
        while(query.next())
        {
            pcrData.name = query.value("name").toString();
            pcrData.scheme = query.value("scheme").toString();
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
        return pcrData;
    }

    return pcrData;
}

//同时获取多条PCR策略
QMap<QString, QJsonObject> DBManager::getPCRStrategy(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.pcr_config WHERE name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }
    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["name"] = query.value("name").toString();

            QString schemeStr = query.value("scheme").toString();
            QJsonDocument schemeDoc = QJsonDocument::fromJson(schemeStr.toUtf8());
            obj["scheme"] = schemeDoc.object();

            map.insert(query.value("name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取台面信息
QMap<QString, QJsonObject> DBManager::getProcessTable(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.process_table_config WHERE config_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if (query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["config_name"] = query.value("config_name").toString();

            QString ptConfigStr = query.value("pt_config").toString();
            QJsonDocument ptConfigDoc = QJsonDocument::fromJson(ptConfigStr.toUtf8());
            obj["pt_config"] = ptConfigDoc.object();

            obj["carrier_table"] = query.value("carrier_table").toInt();

            QString tableUIConfigStr = query.value("table_ui_config").toString();
            QJsonDocument tableUIConfigDoc = QJsonDocument::fromJson(tableUIConfigStr.toUtf8());
            obj["table_ui_config"] = tableUIConfigDoc.object();

            map.insert(query.value("config_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

//获取一条载架信息
QJsonObject DBManager::getSingleCarrierTable(int id)
{
    QJsonObject obj;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.carrier_table_config WHERE carrier_table_cfg_id = :id";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":id", id);

    if(query.exec() && query.next())
    {
        obj["config_name"] = query.value("config_name").toString();

        QString ctConfigStr = query.value("ct_config").toString();
        QJsonDocument ctConfigDoc = QJsonDocument::fromJson(ctConfigStr.toUtf8());
        obj["ct_config"] = ctConfigDoc.object();
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return obj;
}

//获取一条热封策略
QJsonObject DBManager::getSingleHeatSealStrategy(QString name)
{
    QJsonObject obj;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.heat_seal_strategy WHERE strategy_name = :strategy_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":strategy_name", name);

    if(query.exec() && query.next())
    {
        obj["target_temperature"] = query.value("target_temperature").toInt();
        obj["seal_time"] = query.value("seal_time").toInt();
        obj["strategy_name"] = query.value("strategy_name").toString();
        obj["c_name"] = query.value("c_name").toString();
    }
    else
    {
        qWarning() << "get heat_seal_strategy failed:" << query.lastError().text();
    }

    return obj;
}

//根据名称获取载架id
int DBManager::getSingleCarrierIdByName(const QString &configName)
{
    int id = -1;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT carrier_table_cfg_id FROM public.carrier_table_config WHERE config_name = :config_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":config_name", configName);

    if(query.exec() && query.next())
    {
        id = query.value(0).toInt();
    }
    else
    {
        qWarning() << "获取载架id失败:" << query.lastError().text();
    }

    return id;
}

//获取流程信息
QMap<QString, QJsonObject> DBManager::getSchemeTable(const QVector<QString> &names)
{
    QMap<QString, QJsonObject> map;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT * FROM public.workflow_config WHERE sub_c_name IN (";
    for(int i = 0; i < names.size(); ++i)
    {
        queryStr += (i > 0 ? "," : "" ) + QString("?");
    }
    queryStr += ")";

    QSqlQuery query(db);
    query.prepare(queryStr);
    for(const QString &name : names)
    {
        query.addBindValue(name);
    }

    if(query.exec())
    {
        while(query.next())
        {
            QJsonObject obj;
            obj["sub_name"] = query.value("sub_name").toString();
            obj["sub_c_name"] = query.value("sub_c_name").toString();

            QString subConfigStr = query.value("sub_config").toString();
            QJsonDocument subConfigDoc = QJsonDocument::fromJson(subConfigStr.toUtf8());
            obj["sub_config"] = subConfigDoc.object();

            obj["is_config"] = query.value("is_config").toInt();

            QString subUIStr = query.value("sub_ui").toString();
            QJsonDocument subUIDoc = QJsonDocument::fromJson(subUIStr.toUtf8());
            obj["sub_ui"] = subUIDoc.object();

            obj["flux"] = query.value("flux").toInt();

            obj["create_time"] = query.value("create_time").toDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
            obj["modify_time"] = query.value("modify_time").toDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");

            obj["description"] = query.value("description").toString();
            obj["is_child_node"] = query.value("is_child_node").toBool();
            obj["is_machine"] = query.value("is_machine").toString();

            map.insert(query.value("sub_c_name").toString(), obj);
        }
    }
    else
    {
        qWarning() << "Query execution failed:" << query.lastError().text();
    }

    return map;
}

void DBManager::startTransaction()
{
    QSqlDatabase db = getDataBaseForCurrentThread();

     if(db.driver()->hasFeature(QSqlDriver::Transactions))
     {
         if(db.transaction())
         {
             qDebug() << "开启事务：" << db.connectionName();
         }
         else
         {
             qDebug() << "无法开启事务：" << db.connectionName();
         }
     }
     else
     {
         qDebug() << "不支持事务：" << db.connectionName();
     }
}

void DBManager::commitTransaction()
{
    QSqlDatabase db = getDataBaseForCurrentThread();

    if (db.commit())
    {
        qDebug() << "提交事务：" << db.connectionName();
    }
    else
    {
        qDebug() << "无法提交事务：" << db.connectionName();
    }
}

void DBManager::rollbackTransaction()
{
    QSqlDatabase db = getDataBaseForCurrentThread();

    if(db.rollback())
    {
        qDebug() << "回滚事务：" << db.connectionName();
    }
    else
    {
        qDebug() << "无法回滚事务：" << db.connectionName();
    }
}

//检查重名
CheckResult DBManager::checkForDuplicate(const QString &tableName, const QString &colName, const QString &checkName)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = QString("SELECT %1 FROM public.%2 WHERE %1 = :checkName")
                        .arg(colName, tableName);
    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":checkName", checkName);

    if(!query.exec())
    {
        qDebug() << "查询重名失败：" << checkName << colName << " " << query.lastError();
        return QueryError;
    }

    if(query.next() && query.value(0).toString() == checkName)
    {
        return DuplicateExists;
    }

    return NoDuplication;
}

//更新单条流程
bool DBManager::updateSingleScheme(const WorkFlowTableData &scheme)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.workflow_config SET "
                       "sub_name = :sub_name, "
                       "sub_config = :sub_config, "
                       "is_config = :is_config, "
                       "sub_ui = :sub_ui, "
                       "flux = :flux, "
                       "create_time = :create_time, "
                       "modify_time = :modify_time, "
                       "import_time = :import_time, "
                       "description = :description, "
                       "is_child_node = :is_child_node, "
                       "is_machine = :is_machine "
                       "WHERE sub_c_name = :sub_c_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":sub_name", scheme.subName);
    query.bindValue(":sub_config", scheme.subConfig);
    query.bindValue(":is_config", scheme.isConfig);
    query.bindValue(":sub_ui", scheme.subUi);
    query.bindValue(":flux", scheme.flux);
    query.bindValue(":create_time", scheme.createTime.toString("yyyy-MM-dd HH:mm:ss.zzz"));
    query.bindValue(":modify_time", scheme.modifyTime.toString("yyyy-MM-dd HH:mm:ss.zzz"));
    //get current time
    query.bindValue(":import_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz"));
    query.bindValue(":description", scheme.description);
    query.bindValue(":is_child_node", scheme.isChildNode);
    query.bindValue(":is_machine", scheme.isMachine);
    query.bindValue(":sub_c_name", scheme.subCName);

    if(!query.exec())
    {
        qWarning() << "更新重名方案：" << scheme.subCName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条流程
bool DBManager::insertSingleScheme(const WorkFlowTableData &scheme)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.workflow_config (sub_name, sub_c_name, sub_config, is_config, sub_ui, flux, create_time, modify_time, import_time, description, is_child_node, is_machine) "
                       "VALUES (:sub_name, :sub_c_name, :sub_config, :is_config, :sub_ui, :flux, :create_time, :modify_time, :import_time, :description, :is_child_node, :is_machine)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":sub_c_name", scheme.subCName);
    query.bindValue(":sub_name", scheme.subName);
    query.bindValue(":sub_config", scheme.subConfig);
    query.bindValue(":is_config", scheme.isConfig);
    query.bindValue(":sub_ui", scheme.subUi);
    query.bindValue(":flux", scheme.flux);
    query.bindValue(":create_time", scheme.createTime.toString("yyyy-MM-dd HH:mm:ss.zzz"));
    query.bindValue(":modify_time", scheme.modifyTime.toString("yyyy-MM-dd HH:mm:ss.zzz"));
    //get current time
    query.bindValue(":import_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz"));
    query.bindValue(":description", scheme.description);
    query.bindValue(":is_child_node", scheme.isChildNode);
    query.bindValue(":is_machine", scheme.isMachine);

    if(!query.exec())
    {
        qWarning() << "插入新方案：" << scheme.subCName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//新建一条table_information记录
bool DBManager::insertSingleRecordToTableInformation(const QString &schemeName, const QString &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.table_information (sub_c_name, config, carrier_table_config) "
                       "VALUES (:sub_c_name, :config, :carrier_table_config)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":sub_c_name", schemeName);
    query.bindValue(":config", config);
    query.bindValue(":carrier_table_config", "{}");

    if(!query.exec())
    {
        qWarning() << "插入新方案：" << schemeName << "至table_information表中失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条载架
bool DBManager::updateSingleCarrier(const CarrierTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.carrier_table_config SET "
                       "ct_config = :ct_config "
                       "WHERE config_name = :config_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":ct_config", config.ct_config);
    query.bindValue(":config_name", config.configName);

    if(!query.exec())
    {
        qWarning() << "更新重名载架：" << config.configName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条载架
bool DBManager::insertSingleCarrier(const CarrierTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.carrier_table_config (config_name, ct_config) "
                       "VALUES (:config_name, :ct_config)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    qDebug() << "config.configName:" << config.configName;
    query.bindValue(":config_name", config.configName);
    query.bindValue(":ct_config", config.ct_config);

    if(!query.exec())
    {
        qWarning() << "插入新载架：" << config.configName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条台面
bool DBManager::updateSingleTable(const ProcessTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.process_table_config SET "
                       "pt_config = :pt_config, "
                       "table_ui_config = :table_ui_config "
                       "WHERE config_name = :config_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":config_name", config.configName);
    query.bindValue(":pt_config", config.ptConfig);
    query.bindValue(":table_ui_config", config.tableUiConfig);

    if(!query.exec())
    {
        qWarning() << "更新重名台面：" << config.configName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条台面
bool DBManager::insertSingleTable(const ProcessTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.process_table_config (config_name, pt_config, carrier_table, table_ui_config) "
                       "VALUES (:config_name, :pt_config, :carrier_table, :table_ui_config)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":config_name", config.configName);
    query.bindValue(":pt_config", config.ptConfig);
    query.bindValue(":carrier_table", config.carrierTable);
    query.bindValue(":table_ui_config", config.tableUiConfig);

    if(!query.exec())
    {
        qWarning() << "插入新台面：" << config.configName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新吸液策略
bool DBManager::updateSingleAspirate(const AspirateStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.dp_strategy_aspirate SET "
                       "pre_aspirate_volume = :pre_aspirate_volume, "
                       "aspirate_compensate_volume = :aspirate_compensate_volume, "
                       "first_volume_ratio = :first_volume_ratio, "
                       "second_volume_ratio = :second_volume_ratio, "
                       "aspirate_speed_1 = :aspirate_speed_1, "
                       "aspirate_speed_2 = :aspirate_speed_2, "
                       "aspirate_wait_time = :aspirate_wait_time, "
                       "underliquid_wait_time = :underliquid_wait_time, "
                       "squirt_trim_volume = :squirt_trim_volume, "
                       "squirt_trim_speed = :squirt_trim_speed, "
                       "leave_liquid_z_speed = :leave_liquid_z_speed, "
                       "leave_liquid_z_position = :leave_liquid_z_position, "
                       "post_aspirate_speed = :post_aspirate_speed, "
                       "post_aspirate_volume = :post_aspirate_volume, "
                       "transferpette_config_id = :transferpette_config_id, "
                       "aspirate_squirt_wait_time = :aspirate_squirt_wait_time, "
                       "c_name = :c_name "
                       "WHERE strategy_name = :strategy_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":pre_aspirate_volume", config.preAspirateVlume);
    query.bindValue(":aspirate_compensate_volume", config.aspirateCompensateVolume);
    query.bindValue(":first_volume_ratio", config.firstVolumeRatio);
    query.bindValue(":second_volume_ratio", config.secondVolumeRatio);
    query.bindValue(":aspirate_speed_1", config.aspirateSpeed_1);
    query.bindValue(":aspirate_speed_2", config.aspirateSpeed_2);
    query.bindValue(":aspirate_wait_time", config.aspirateWaitTime);
    query.bindValue(":underliquid_wait_time", config.underLiquidWaitTime);
    query.bindValue(":squirt_trim_volume", config.squirtTrimVolume);
    query.bindValue(":squirt_trim_speed", config.squirtTrimSpeed);
    query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
    query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
    query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
    query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
    query.bindValue(":strategy_name", config.strategyName);
    query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
    query.bindValue(":aspirate_squirt_wait_time", config.aspirateSquirtWaitTime);
    query.bindValue(":c_name", config.cname);

    if(!query.exec())
    {
        qWarning() << "更新重名吸液策略：" << config.strategyName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条吸液策略
bool DBManager::insertSingleAspirate(const AspirateStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.dp_strategy_aspirate (pre_aspirate_volume, aspirate_compensate_volume, first_volume_ratio, second_volume_ratio, aspirate_speed_1, aspirate_speed_2, aspirate_wait_time, "
                       "underliquid_wait_time, squirt_trim_volume, squirt_trim_speed, leave_liquid_z_speed, leave_liquid_z_position, post_aspirate_speed, post_aspirate_volume, strategy_name, "
                       "transferpette_config_id, aspirate_squirt_wait_time, c_name) "
                       "VALUES (:pre_aspirate_volume, :aspirate_compensate_volume, :first_volume_ratio, :second_volume_ratio, :aspirate_speed_1, :aspirate_speed_2, :aspirate_wait_time, :underliquid_wait_time, "
                       ":squirt_trim_volume, :squirt_trim_speed, :leave_liquid_z_speed, :leave_liquid_z_position, :post_aspirate_speed, :post_aspirate_volume, :strategy_name, :transferpette_config_id, "
                       ":aspirate_squirt_wait_time, :c_name)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":pre_aspirate_volume", config.preAspirateVlume);
    query.bindValue(":aspirate_compensate_volume", config.aspirateCompensateVolume);
    query.bindValue(":first_volume_ratio", config.firstVolumeRatio);
    query.bindValue(":second_volume_ratio", config.secondVolumeRatio);
    query.bindValue(":aspirate_speed_1", config.aspirateSpeed_1);
    query.bindValue(":aspirate_speed_2", config.aspirateSpeed_2);
    query.bindValue(":aspirate_wait_time", config.aspirateWaitTime);
    query.bindValue(":underliquid_wait_time", config.underLiquidWaitTime);
    query.bindValue(":squirt_trim_volume", config.squirtTrimVolume);
    query.bindValue(":squirt_trim_speed", config.squirtTrimSpeed);
    query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
    query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
    query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
    query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
    query.bindValue(":strategy_name", config.strategyName);
    query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
    query.bindValue(":aspirate_squirt_wait_time", config.aspirateSquirtWaitTime);
    query.bindValue(":c_name", config.cname);

    if(!query.exec())
    {
        qWarning() << "插入吸液策略：" << config.cname << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条喷液策略
bool DBManager::updateSingleSquirt(const SquirtStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
        QString queryStr = "UPDATE public.dp_strategy_squirt SET "
                           "first_volume_ratio = :first_volume_ratio, "
                           "squirt_speed_1 = :squirt_speed_1, "
                           "second_volume_ratio = :second_volume_ratio, "
                           "squirt_compensate_volume = :squirt_compensate_volume, "
                           "squirt_speed_2 = :squirt_speed_2, "
                           "second_wait_time = :second_wait_time, "
                           "first_wait_time = :first_wait_time, "
                           "leave_liquid_z_position = :leave_liquid_z_position, "
                           "leave_liquid_z_speed = :leave_liquid_z_speed, "
                           "post_aspirate_volume = :post_aspirate_volume, "
                           "post_aspirate_speed = :post_aspirate_speed, "
                           "transferpette_config_id = :transferpette_config_id, "
                           "c_name = :c_name "
                           "WHERE strategy_name = :strategy_name";

        QSqlQuery query(db);
        query.prepare(queryStr);
        query.bindValue(":strategy_name", config.strategyName);
        query.bindValue(":first_volume_ratio", config.firstVolumeRatio);
        query.bindValue(":squirt_speed_1", config.squirtSpeed_1);
        query.bindValue(":second_volume_ratio", config.secondVolumeRatio);
        query.bindValue(":squirt_compensate_volume", config.squirtCompensateVolume);
        query.bindValue(":squirt_speed_2", config.squirtSpeed_2);
        query.bindValue(":second_wait_time", config.secondWaitTime);
        query.bindValue(":first_wait_time", config.firstWaitTime);
        query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
        query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
        query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
        query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
        query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
        query.bindValue(":c_name", config.cname);

        if(!query.exec())
        {
            qWarning() << "更新重名喷液策略：" << config.strategyName << "失败：" << query.lastError().text();
            return false;
        }

        return true;
}

//插入单条喷液策略
bool DBManager::insertSingleSquirt(const SquirtStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.dp_strategy_squirt (strategy_name, first_volume_ratio, squirt_speed_1, second_volume_ratio, squirt_speed_2, squirt_compensate_volume, "
                       "second_wait_time, first_wait_time, leave_liquid_z_position, leave_liquid_z_speed, post_aspirate_volume, post_aspirate_speed, transferpette_config_id, c_name) "
                       "VALUES (:strategy_name, :first_volume_ratio, :squirt_speed_1, :second_volume_ratio, :squirt_speed_2, :squirt_compensate_volume, "
                       ":second_wait_time, :first_wait_time, :leave_liquid_z_position, :leave_liquid_z_speed, :post_aspirate_volume, :post_aspirate_speed, :transferpette_config_id, :c_name)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":strategy_name", config.strategyName);
    query.bindValue(":first_volume_ratio", config.firstVolumeRatio);
    query.bindValue(":squirt_speed_1", config.squirtSpeed_1);
    query.bindValue(":second_volume_ratio", config.secondVolumeRatio);
    query.bindValue(":squirt_speed_2", config.squirtSpeed_2);
    query.bindValue(":squirt_compensate_volume", config.squirtCompensateVolume);
    query.bindValue(":second_wait_time", config.secondWaitTime);
    query.bindValue(":first_wait_time", config.firstWaitTime);
    query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
    query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
    query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
    query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
    query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
    query.bindValue(":c_name", config.cname);

    if(!query.exec())
    {
        qWarning() << "插入喷液策略：" << config.strategyName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条吹打策略
bool DBManager::updateSingleBlow(const BlowStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
        QString queryStr = "UPDATE public.dp_strategy_blow SET "
                           "first_aspirate_ratio_1 = :first_aspirate_ratio_1, "
                           "first_aspirate_speed_1 = :first_aspirate_speed_1, "
                           "first_aspirate_ratio_2 = :first_aspirate_ratio_2, "
                           "first_aspirate_speed_2 = :first_aspirate_speed_2, "
                           "first_aspirate_wait_1 = :first_aspirate_wait_1, "
                           "first_aspirate_wait_2 = :first_aspirate_wait_2, "
                           "blow_ratio = :blow_ratio, "
                           "blow_speed = :blow_speed, "
                           "last_squirt_compensate_volume = :last_squirt_compensate_volume, "
                           "last_squirt_ratio_1 = :last_squirt_ratio_1, "
                           "last_squirt_speed_1 = :last_squirt_speed_1, "
                           "leave_liquid_z_position = :leave_liquid_z_position, "
                           "leave_liquid_z_speed = :leave_liquid_z_speed, "
                           "post_aspirate_volume = :post_aspirate_volume, "
                           "post_aspirate_speed = :post_aspirate_speed, "
                           "last_squirt_ratio_2 = :last_squirt_ratio_2, "
                           "last_squirt_wait_1 = :last_squirt_wait_1, "
                           "pre_aspirate_volume = :pre_aspirate_volume, "
                           "transferpette_config_id = :transferpette_config_id, "
                           "last_squirt_wait_2 = :last_squirt_wait_2, "
                           "last_squirt_speed_2 = :last_squirt_speed_2, "
                           "c_name = :c_name "
                           "WHERE strategy_name = :strategy_name";

        QSqlQuery query(db);
        query.prepare(queryStr);
        query.bindValue(":strategy_name", config.strategyName);
        query.bindValue(":first_aspirate_ratio_1", config.firstAspirateRatio_1);
        query.bindValue(":first_aspirate_speed_1", config.firstAspirateSpeed_1);
        query.bindValue(":first_aspirate_ratio_2", config.firstAspirateRatio_2);
        query.bindValue(":first_aspirate_speed_2", config.firstAspirateSpeed_2);
        query.bindValue(":first_aspirate_wait_1", config.firstAspirateWait_1);
        query.bindValue(":first_aspirate_wait_2", config.firstAspirateWait_2);
        query.bindValue(":blow_ratio", config.blowRatio);
        query.bindValue(":blow_speed", config.blowSpeed);
        query.bindValue(":last_squirt_compensate_volume", config.lastSquirtCompensateVolume);
        query.bindValue(":last_squirt_ratio_1", config.lastSquirtRatio_1);
        query.bindValue(":last_squirt_speed_1", config.lastSquirtSpeed_1);
        query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
        query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
        query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
        query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
        query.bindValue(":last_squirt_ratio_2", config.lastSquirtRatio_2);
        query.bindValue(":last_squirt_wait_1", config.lastSquirtWait_1);
        query.bindValue(":pre_aspirate_volume", config.preAspirateVolume);
        query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
        query.bindValue(":last_squirt_wait_2", config.lastSquirtWait_2);
        query.bindValue(":last_squirt_speed_2", config.lastSquirtSpeed_2);
        query.bindValue(":c_name", config.cname);

        if(!query.exec())
        {
            qWarning() << "更新重名吹液策略：" << config.strategyName << "失败：" << query.lastError().text();
            return false;
        }

        return true;
}

//插入单条吹打策略
bool DBManager::insertSingleBlow(const BlowStrategyTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.dp_strategy_blow (strategy_name, first_aspirate_ratio_1, first_aspirate_speed_1, "
                       "first_aspirate_ratio_2, first_aspirate_speed_2, first_aspirate_wait_1, first_aspirate_wait_2, blow_ratio, blow_speed, "
                       "last_squirt_compensate_volume, last_squirt_ratio_1, last_squirt_speed_1, leave_liquid_z_position, leave_liquid_z_speed, "
                       "post_aspirate_volume, post_aspirate_speed, last_squirt_ratio_2, last_squirt_wait_1, pre_aspirate_volume, "
                       "transferpette_config_id, last_squirt_wait_2, last_squirt_speed_2, c_name) "
                       "VALUES (:strategy_name, :first_aspirate_ratio_1, :first_aspirate_speed_1, "
                       ":first_aspirate_ratio_2, :first_aspirate_speed_2, :first_aspirate_wait_1, :first_aspirate_wait_2, :blow_ratio, :blow_speed, "
                       ":last_squirt_compensate_volume, :last_squirt_ratio_1, :last_squirt_speed_1, :leave_liquid_z_position, :leave_liquid_z_speed, "
                       ":post_aspirate_volume, :post_aspirate_speed, :last_squirt_ratio_2, :last_squirt_wait_1, :pre_aspirate_volume, "
                       ":transferpette_config_id, :last_squirt_wait_2, :last_squirt_speed_2, :c_name)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":strategy_name", config.strategyName);
    query.bindValue(":first_aspirate_ratio_1", config.firstAspirateRatio_1);
    query.bindValue(":first_aspirate_speed_1", config.firstAspirateSpeed_1);
    query.bindValue(":first_aspirate_ratio_2", config.firstAspirateRatio_2);
    query.bindValue(":first_aspirate_speed_2", config.firstAspirateSpeed_2);
    query.bindValue(":first_aspirate_wait_1", config.firstAspirateWait_1);
    query.bindValue(":first_aspirate_wait_2", config.firstAspirateWait_2);
    query.bindValue(":blow_ratio", config.blowRatio);
    query.bindValue(":blow_speed", config.blowSpeed);
    query.bindValue(":last_squirt_compensate_volume", config.lastSquirtCompensateVolume);
    query.bindValue(":last_squirt_ratio_1", config.lastSquirtRatio_1);
    query.bindValue(":last_squirt_speed_1", config.lastSquirtSpeed_1);
    query.bindValue(":leave_liquid_z_position", config.leaveLiquidZPosition);
    query.bindValue(":leave_liquid_z_speed", config.leaveLiquidZSpeed);
    query.bindValue(":post_aspirate_volume", config.postAspirateVolume);
    query.bindValue(":post_aspirate_speed", config.postAspirateSpeed);
    query.bindValue(":last_squirt_ratio_2", config.lastSquirtRatio_2);
    query.bindValue(":last_squirt_wait_1", config.lastSquirtWait_1);
    query.bindValue(":pre_aspirate_volume", config.preAspirateVolume);
    query.bindValue(":transferpette_config_id", config.transferpetteConfigId);
    query.bindValue(":last_squirt_wait_2", config.lastSquirtWait_2);
    query.bindValue(":last_squirt_speed_2", config.lastSquirtSpeed_2);
    query.bindValue(":c_name", config.cname);

    if(!query.exec())
    {
        qWarning() << "插入吹液策略：" << config.strategyName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条补偿策略
bool DBManager::updateSingleCompensate(const MateriaTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.material_kb SET "
                       "material = :material, "
                       "k_value = :k_value, "
                       "b_value = :b_value, "
                       "c_name = :c_name "
                       "WHERE material_kb_name = :material_kb_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":material", config.material);
    query.bindValue(":k_value", config.kValue);
    query.bindValue(":b_value", config.bValue);
    query.bindValue(":material_kb_name", config.materialKbName);
    query.bindValue(":c_name", config.cname);

    if (!query.exec()) {
        qWarning() << "更新补偿策略：" << config.materialKbName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条热封策略
bool DBManager::updateSingleHeatSeal(const HeatSealTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.heat_seal_strategy SET "
                       "target_temperature = :target_temperature, "
                       "seal_time = :seal_time, "
                       "c_name = :c_name "
                       "WHERE strategy_name = :strategy_name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":target_temperature", config.targetTem);
    query.bindValue(":seal_time", config.sealTime);
    query.bindValue(":strategy_name", config.strategyName);
    query.bindValue(":c_name", config.cname);

    if (!query.exec()) {
        qWarning() << "更新热封策略：" << config.strategyName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条热封策略
bool DBManager::insertSingleHeatSeal(const HeatSealTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.heat_seal_strategy (target_temperature, seal_time, c_name, strategy_name) "
                       "VALUES (:target_temperature, :seal_time, :c_name, :strategy_name)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":target_temperature", config.targetTem);
    query.bindValue(":seal_time", config.sealTime);
    query.bindValue(":c_name", config.cname);
    query.bindValue(":strategy_name", config.strategyName);

    if (!query.exec()) {
        qWarning() << "插入热封策略：" << config.strategyName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条吹打策略
bool DBManager::insertSingleCompensate(const MateriaTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.material_kb (material, k_value, b_value, material_kb_name, c_name) "
                       "VALUES (:material, :k_value, :b_value, :material_kb_name, :c_name)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":material", config.material);
    query.bindValue(":k_value", config.kValue);
    query.bindValue(":b_value", config.bValue);
    query.bindValue(":material_kb_name", config.materialKbName);
    query.bindValue(":c_name", config.cname);

    if (!query.exec()) {
        qWarning() << "插入补偿策略：" << config.materialKbName << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//更新单条PCR策略
bool DBManager::updateSinglePCR(const PCRTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "UPDATE public.pcr_config SET "
                       "scheme = :scheme "
                       "WHERE name = :name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":name", config.name);
    query.bindValue(":scheme", config.scheme);

    if (!query.exec()) {
        qWarning() << "更新PCR方案：" << config.name << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//插入单条PCR策略
bool DBManager::insertSinglePCR(const PCRTableData &config)
{
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "INSERT INTO public.pcr_config (name, scheme) "
                       "VALUES (:name, :scheme)";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":name", config.name);
    query.bindValue(":scheme", config.scheme);

    if (!query.exec()) {
        qWarning() << "插入PCR方案：" << config.name << "失败：" << query.lastError().text();
        return false;
    }

    return true;
}

//根据Tip头名称来查找其类型
QString DBManager::getTipCapacityByName(const QString &name)
{
    QString capacity;
    QSqlDatabase db = getDataBaseForCurrentThread();
    QString queryStr = "SELECT head_capacity FROM public.tip_head_config WHERE name = :name";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":name", name);

    if(query.exec() && query.next())
    {
        capacity = query.value(0).toString();
    }
    else
    {
        qWarning() << "获取" << name << "的类型失败:" << query.lastError().text();
    }

    return capacity;
}
