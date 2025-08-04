#include "consumetable.h"
#include "dbmanager.h"
#include "global.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "controller/jsondataanalyzer.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QColor>
#include <convertdatatoframe.h>

ConsumeTable::ConsumeTable(QObject *parent)
    : QObject{parent}
{

}

QMap<int, TipStatus> ConsumeTable::getCavity3TipNum() const
{
    return m_cavity3TipNum;
}

QMap<int, TipStatus> ConsumeTable::getCavity1TipNum() const
{
    return m_cavity1TipNum;
}

void ConsumeTable::setWorkFlowName(const QString &workFlowName)
{
    m_workFlowName = workFlowName;
}

Consume ConsumeTable::getConsume(int pos)
{
    return m_mapConsumeTable.value(pos);
}

const QString &ConsumeTable::tableName() const
{
    return m_tableName;
}

//设置台面配置
void ConsumeTable::setTableWorkFlowName(const ConfigUI &configUI)
{
    m_workFlowName.clear();
    m_tableName.clear();
    m_workFlowName = configUI.workFlowName;
    m_tableName = configUI.tableConfigName;
    //上位机台面json
    m_tableUIConfig = configUI.table_ui_config;
    updateTable();
}

QVector<Stock> ConsumeTable::getStock(int pos)
{
    return  m_mapConsumeTable.value(pos).materials;
}

const TableConfig &ConsumeTable::tableData() const
{
    return m_tableData;
}

ConsumeTable& ConsumeTable::getInstance()
{
    static ConsumeTable instance;
    return instance;
}

void ConsumeTable::clearStackTipNum()
{
    m_cavity1TipNum.clear();
    m_cavity3TipNum.clear();
}

void ConsumeTable::updateTable()
{
    //读取解析耗材、试剂、堆栈Tip头盒数
    m_mapConsumeTable.clear();
    clearStackTipNum();
    JsonDataAnalyzer::instance()->parseConsume(m_tableUIConfig.toUtf8(), m_mapConsumeTable, m_cavity1TipNum, m_cavity3TipNum);
}
