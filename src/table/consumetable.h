#ifndef CONSUMETABLE_H
#define CONSUMETABLE_H

#include <QObject>
#include <QColor>

#include "tableinfo.h"
#include "controller/dbmanager.h"

class ConsumeTable : public QObject
{
    Q_OBJECT
public:
    static ConsumeTable& getInstance();

    //清空堆栈Tip头结构体
    void clearStackTipNum();
    void updateTable();
    const TableConfig &tableData() const;
    const QString &tableName() const;
    void setTableWorkFlowName(const ConfigUI &configUI);

    //根据位置id获取试剂
    QVector<Stock> getStock(int pos);
    //根据位置id获取台面结构体
    Consume getConsume(int pos);

    void setWorkFlowName(const QString &workFlowName);

    QMap<int, TipStatus> getCavity1TipNum() const;
    QMap<int, TipStatus> getCavity3TipNum() const;

private:
    explicit ConsumeTable(QObject *parent = nullptr);
    TableConfig m_tableData;
    QString m_tableName;
    QString m_workFlowName;
    QMap<int, Consume> m_mapConsumeTable;    //载架id与耗材信息
    QMap<int, TipStatus> m_cavity1TipNum;   //腔室1所需tip头盒
    QMap<int, TipStatus> m_cavity3TipNum;   //腔室3所需tip头盒
    QString m_tableUIConfig;
};

#endif // CONSUMETABLE_H
