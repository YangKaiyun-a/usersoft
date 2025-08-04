#ifndef DBMANAGER_H
#define DBMANAGER_H
#include "data/global.h"
#include "settings/devinfo.h"

#include <QObject>
#include <QDateTime>
#include <QMutex>
#include <QDebug>
#include <QSqlDatabase>

class QSqlDatabase;

struct WorkflowSysParam {
    QString sub_c_name;           //流程中文名
    QStringList processNames;     //圆形大节点
    QStringList table1NavagationName; //腔室1引导页面
    QStringList table3NavagationName;//腔室3引导页面
    QString cavityRunningTime1;
    QString cavityRunningTime3;
    QString flowRunningTime;
};

struct ConfigUI{
    QString workFlowName;       //流程名称
    QString tableConfigName ;   //台面名称
    QString sub_ui;             //上位机流程json
    QString table_ui_config;    //上位机台面json
    int flux;
};

struct StorageInfo{
    int tableId;
    int storageId;
    QString name;
};

//系统参数结构体
struct SysParamConfiguration {

    struct Filter {
        int replacementPeriod = 90;     // 过滤器更换周期（天）
        QString installationTime;       // 过滤器安装时间（日期）
        ulong totalUsageDuration = 0;    // 过滤器累计使用时长（小时）
    };

    struct ControlDuct {
        bool enable = true;  // 开启声音提示
    };


    struct SoundAlert {
        bool enable = true;  // 开启声音提示
    };

    struct DoorState{
        int openDoorMode = 1; //门打开方式（1：运行时锁止，0：常开）
    };

    struct Shutdown {
        int ventilationDuration = 30; // 关机前换气时长
        int uvExposureDuration = 30; // 关机前紫外照射时长
    };

    Filter filter;
    ControlDuct controlDuct;
    SoundAlert soundAlert;
    DoorState doorState;
    Shutdown shutdown;
};

struct ShelfTypeInfo{
    int id;
    int cellId;
    QString name;
    int row;
    int col;
};

struct WorkFlowTableData {
    QString subName;
    QString subCName;
    QString subConfig;
    int isConfig;
    QString subUi;
    int flux;
    QDateTime createTime;
    QDateTime modifyTime;
    QDateTime importTime;
    QString description;
    bool isChildNode;
    QString isMachine;
};

struct ProcessTableData {
    QString configName;
    QString ptConfig;
    int carrierTable;
    QString tableUiConfig;
};

struct CarrierTableData {
    QString configName;
    QString ct_config;
};

struct PCRTableData {
    QString name;
    QString scheme;
};

struct MateriaTableData {
    QString material;
    int kValue;
    int bValue;
    QString materialKbName;
    QString cname;
};

struct HeatSealTableData {
    QString cname;
    int sealTime;
    QString strategyName;
    int targetTem;
};

struct SquirtStrategyTableData {
    QString strategyName;
    QString cname;
    int firstVolumeRatio;
    int squirtSpeed_1;
    int secondVolumeRatio;
    int squirtCompensateVolume;
    int squirtSpeed_2;
    int secondWaitTime;
    int firstWaitTime;
    int leaveLiquidZPosition;
    int leaveLiquidZSpeed;
    int postAspirateVolume;
    int postAspirateSpeed;
    int transferpetteConfigId;
};

struct BlowStrategyTableData {
    QString strategyName;
    QString cname;
    int firstAspirateRatio_1;
    int firstAspirateSpeed_1;
    int firstAspirateRatio_2;
    int firstAspirateSpeed_2;
    int firstAspirateWait_1;
    int firstAspirateWait_2;
    int blowRatio;
    int blowSpeed;
    int lastSquirtCompensateVolume;
    int lastSquirtRatio_1;
    int lastSquirtSpeed_1;
    int leaveLiquidZPosition;
    int leaveLiquidZSpeed;
    int postAspirateVolume;
    int postAspirateSpeed;
    int lastSquirtRatio_2;
    int lastSquirtWait_1;
    int preAspirateVolume;
    int transferpetteConfigId;
    int lastSquirtWait_2;
    int lastSquirtSpeed_2;
};

struct AspirateStrategyTableData {
    int preAspirateVlume;
    int aspirateCompensateVolume;
    int firstVolumeRatio;
    int secondVolumeRatio;
    int aspirateSpeed_1;
    int aspirateSpeed_2;
    int aspirateWaitTime;
    int underLiquidWaitTime;
    int squirtTrimVolume;
    int squirtTrimSpeed;
    int leaveLiquidZSpeed;
    int leaveLiquidZPosition;
    int postAspirateSpeed;
    int postAspirateVolume;
    QString strategyName;
    QString cname;
    int transferpetteConfigId;
    int aspirateSquirtWaitTime;
};

//收集导出时从中位机json获取该流程中所用的策略和台面名称
struct SchemeMaterialsName {
    QVector<QString> schemeNameVector;
    QVector<QString> processTableNameVector;
    QVector<QString> carrierTableNameVector;
    QVector<QString> compenStrategyVector;
    QVector<QString> aspirateStrategyVector;
    QVector<QString> squirtStrategyVector;
    QVector<QString> blowStrategyVector;
    QVector<QString> tc48SchemeVector;
};

//收集导入时的流程相关信息
struct SchemeAllMaterials {
    QVector<WorkFlowTableData> schemeVector;
    QVector<ProcessTableData> processTableVector;
    QVector<CarrierTableData> carrierTableVector;
    QVector<MateriaTableData> compenStrategyVector;
    QVector<HeatSealTableData> heatSealStrategyVector;
    QVector<AspirateStrategyTableData> aspirateStrategyVector;
    QVector<SquirtStrategyTableData> squirtStrategyVector;
    QVector<BlowStrategyTableData> blowStrategyVector;
    QVector<PCRTableData> tc48SchemeVector;
};

enum CheckResult {
    NoDuplication = 0,
    DuplicateExists,
    QueryError
};


class DBManager : public QObject
{
    Q_OBJECT
    enum NodeTableEnum{
        id=0,
        node_name, //动作节点的名称
        node_c_name, //动作节点的名称(中文)
        node_config, //动作对应的json
        node_property,
        is_config //是否可配置
    };

public:
    static DBManager  *instance();
    QSqlDatabase getDataBaseForCurrentThread();
    bool connectDataBase();
    bool closeDataBase();
    QMap<QString,int> listNode();
    QMap<QString,int> listBoardName();
    QMap<QString,StorageInfo> listBoardInfo();
    int getLiquidVolum(QString boardName,int shelfCellNumber);
    QString getConsumeTableJson(const QString&);
    ProcessTableData getTableJson(QString tableName);
    QString getMachineId();
    bool setMachineId(QString id);
    QString getMiddleVersion();
    QVector<DeviceVersion> getDeviceVersion();
    QStringList getWorkFlowNames(QString machine,bool isChildNode);
    QVector<WorkFlowTableData> selectWorkflowConfigs();
    WorkFlowTableData getWorkflowConfigBySubCName(const QString& subCName);
    SysParamConfiguration getSysParam();
    bool saveSysParamConfiguration(const SysParamConfiguration& config);

    SysParamConfiguration parseSysParamJson(const QByteArray& jsonData);
    QString getWorkflowSysParamBySubCName(const QString& subCName);
    //导出pcr温度数据
    bool exportPcrTemperature();
    //解析标志节点
    QVector<GlobalData::Node> parseSignNode(const QByteArray& jsonData);

    //更新中位机pcr方案
    bool updateMiddlePcrWorkFlow(QString name, QString config);

    //同时获取多条补偿策略
    QMap<QString, QJsonObject> getMaterials(const QVector<QString> &names);
    //同时获取多条吸液策略
    QMap<QString, QJsonObject> getAspirateStrategy(const QVector<QString> &names);
    //同时获取多条喷液策略
    QMap<QString, QJsonObject> getSquirtStrategy(const QVector<QString> &names);
    //同时获取多条吹打策略
    QMap<QString, QJsonObject> getBlowStrategy(const QVector<QString> &names);
    //获取PCR策略
    PCRTableData getPCRStrategy(QString name);
    //同时获取多条PCR策略
    QMap<QString, QJsonObject> getPCRStrategy(const QVector<QString> &names);
    //同时获取多条台面信息
    QMap<QString, QJsonObject> getProcessTable(const QVector<QString> &names);
    //获取一条载架信息
    QJsonObject getSingleCarrierTable(int id);
    //获取一条热封策略
    QJsonObject getSingleHeatSealStrategy(QString name);
    //根据名称获取载架id
    int getSingleCarrierIdByName(const QString &configName);
    //同时获取多条流程信息
    QMap<QString, QJsonObject> getSchemeTable(const QVector<QString> &names);

    //开启事务
    void startTransaction();
    //提交事务
    void commitTransaction();
    //回滚事务
    void rollbackTransaction();

    //检查重名
    CheckResult checkForDuplicate(const QString &tableName, const QString &colName, const QString &checkName);
    //更新单条流程
    bool updateSingleScheme(const WorkFlowTableData &scheme);
    //插入单条流程
    bool insertSingleScheme(const WorkFlowTableData &scheme);
    //新建一条table_information记录
    bool insertSingleRecordToTableInformation(const QString &schemeName, const QString &config);

    //更新单条载架
    bool updateSingleCarrier(const CarrierTableData &config);
    //插入单条载架
    bool insertSingleCarrier(const CarrierTableData &config);

    //更新单条台面
    bool updateSingleTable(const ProcessTableData &config);
    //插入单条台面
    bool insertSingleTable(const ProcessTableData &config);

    //更新单条吸液策略
    bool updateSingleAspirate(const AspirateStrategyTableData &config);
    //插入单条吸液策略
    bool insertSingleAspirate(const AspirateStrategyTableData &config);

    //更新单条喷液策略
    bool updateSingleSquirt(const SquirtStrategyTableData &config);
    //插入单条喷液策略
    bool insertSingleSquirt(const SquirtStrategyTableData &config);

    //更新单条吹打策略
    bool updateSingleBlow(const BlowStrategyTableData &config);
    //插入单条吹打策略
    bool insertSingleBlow(const BlowStrategyTableData &config);

    //更新单条补偿策略
    bool updateSingleCompensate(const MateriaTableData &config);
    //插入单条补偿策略
    bool insertSingleCompensate(const MateriaTableData &config);

    //更新单条热封策略
    bool updateSingleHeatSeal(const HeatSealTableData &config);
    //插入单条热封策略
    bool insertSingleHeatSeal(const HeatSealTableData &config);

    //更新单条PCR策略
    bool updateSinglePCR(const PCRTableData &config);
    //插入单条PCR策略
    bool insertSinglePCR(const PCRTableData &config);

    //根据Tip头名称来查找其类型
    QString getTipCapacityByName(const QString &name);

private:
    explicit DBManager(QObject *parent = nullptr);
    ~DBManager();
    static DBManager* m_dbManager;
    mutable QMutex m_mutex;
    mutable QSqlDatabase m_db;
    QString m_dbPath;

};

#endif // DBMANAGER_H
