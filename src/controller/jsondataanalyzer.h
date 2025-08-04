#ifndef JSONDATAANALYZER_H
#define JSONDATAANALYZER_H

#include "dbmanager.h"
#include "application.h"
#include "data/global.h"

#include <QObject>
#include <QMutex>
#include <QWaitCondition>



class JsonDataAnalyzer : public QObject
{
    Q_OBJECT
public:
    explicit JsonDataAnalyzer(QObject *parent = nullptr);
    static JsonDataAnalyzer *instance();

    /******************************方案导入导出********************************/
    //处理导出
    QString createMaterialsJson(const SchemeMaterialsName &schemeMaterialsName);
    QString parseSchemeMaterials(const QMap<QString, WorkFlowTableData> &mapCheckedSchemes);
    //从台面获取热封策略
    QJsonObject getHeatSealStrategy(const QJsonObject &ptConfigObj);
    //处理导入
    Status::ImportType parseImportSchemeMaterials(const QString &result);
    SchemeAllMaterials parseJsonToSchemeMaterials(const QString &result);
    //检查重名
    CheckResult checkDuplication(const QString &tableName, const QString &colName, const QString &checkName);
    //处理重名
    void handleDuplication(const QString &stage, const QString &checkName);
    //上传流程
    bool handleAllScheme(const QVector<WorkFlowTableData> &schemeVector);
    //上传台面
    bool handleAllTable(const QVector<ProcessTableData> &tableVector, const QVector<CarrierTableData> &carrierVector);
    //上传所有策略
    bool handleAllStrategy(const SchemeAllMaterials &allStratrgy);
    //吸液策略
    bool handleAspirateStrategy(const QVector<AspirateStrategyTableData> &aspirateVector);
    //喷液策略
    bool handleSquirtStrategy(const QVector<SquirtStrategyTableData> &squirtVector);
    //吹打策略
    bool handleBlowStrategy(const QVector<BlowStrategyTableData> &blowVector);
    //补偿策略
    bool handleCompensateStrategy(const QVector<MateriaTableData> &compensateVector);
    //热封策略
    bool handleHeatSealStrategy(const QVector<HeatSealTableData> &heatSealVector);
    //上传PCR策略
    bool handleAllPCR(const QVector<PCRTableData> &pcrVector);
    //唤醒线程
    void resumeThread(bool isOverWriteAll);
    //取消导入
    void cancelImport();

    /******************************解析json********************************/
    //解析载架json
    QVector<ChamberItem> parseCarrierTableJson(const QString& jsonPath);
    //解析上位机流程参数
    QVector<GlobalData::Node> parseUpperWorkFlowConfig(const QByteArray& jsonData);
    //解析上位机台面json中的耗材、试剂、堆栈Tip头盒数
    void parseConsume(const QByteArray& jsonData, QMap<int,Consume> &mapConsumeTable, QMap<int, TipStatus> &cavity1TipNum, QMap<int, TipStatus> &cavity3TipNum);
    //解析中位机流程json中的台面名称
    QString parseConfig(const QString& jsonConfig);
    //解析table_information
    WorkflowSysParam parseWorkflowSysParam(const QString& jsonData);
    //解析标志节点
    QStringList parseSignNode(const QByteArray& jsonData);
    //组合耗材名称
    QString extractParts(const QString &consumeName);

public slots:
    void onHandleExportData(const QMap<QString, WorkFlowTableData> &mapCheckedSchemes);
    void onHandleImportData(const QString &result);
    void onCancelImport();
    //线程启动时连接数据库
    void onOpenDataBase();
    //线程关闭时关闭数据库
    void onCloseDataBase();

private:
    QMutex m_mutex;
    QWaitCondition m_waitCondition;   //线程等待条件
    QStringList m_materialsCNode;
    bool m_pauseThread = false;
    bool m_overWriteAll = false;
    bool m_cancelled = false;
    static JsonDataAnalyzer* m_jsonAnalyzer;
};

#endif // JSONDATAANALYZER_H
