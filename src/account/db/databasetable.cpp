/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   databasetable.cpp
 * 内容简述: 数据库表虚基类
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#include "databasetable.h"

DataBaseTable::DataBaseTable(QObject *parent)
    : QObject(parent)
{
    mpTableModel = nullptr;
}

DataBaseTable::~DataBaseTable()
{
    deleteLater();
}
/****************************************************************
*** 函数名:   creatTable
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 创建表
*** 输入参数: void
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::creatTable()
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(mStrCreatTableCmd);
    bRes = query.exec();
    if (!bRes)
    {
        qDebug()<<QString("Create %1 failed! Reason: ").arg(mStrTableName)<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   deleteTable
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 删除表
*** 输入参数: void
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::deleteTable()
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("DROP TABLE " + mStrTableName));
    bRes = query.exec();
    if (!bRes)
    {
        qDebug()<<QString("Delete %1 failed! Reason: ").arg(mStrTableName)<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   counts
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取表中记录条数
*** 输入参数: void
*** 输出参数: void
*** 返回值:   int : 条数
****************************************************************/
int DataBaseTable::counts()
{
    int iNum = -1;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("select count(*) from " + mStrTableName));
    bool bRes = query.exec();
    if (bRes)
    {
        while (query.next())
        {
            iNum = query.value(0).toInt();
        }
    }
    else
    {
        qDebug()<<"GetCounts failed! Reason: "<<query.lastError();
    }
    return iNum;
}
/****************************************************************
*** 函数名:   specifiedCounts
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取表中指定条件的记录条数
*** 输入参数: strConstraint : 条件
*** 输出参数: void
*** 返回值:   int : 条数
****************************************************************/
int DataBaseTable::specifiedCounts(const QString strConstraint)
{
    int iNum = -1;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("select count(*) from " + mStrTableName + " WHERE %1;").arg(strConstraint));
    bool bRes = query.exec();
    if (bRes)
    {
        while (query.next())
        {
            iNum = query.value(0).toInt();
        }
    }
    else
    {
        qDebug()<<"GetSpecifiedCounts failed! Reason: "<<query.lastError();
    }
    return iNum;
}
/****************************************************************
*** 函数名:   tableModel
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取表模型
*** 输入参数: void
*** 输出参数: void
*** 返回值:   QSqlTableModel : 表模型
****************************************************************/
QSqlTableModel* DataBaseTable::tableModel() const
{
    return mpTableModel;
}
/****************************************************************
*** 函数名:   emptyRecord
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取一条空记录
*** 输入参数: void
*** 输出参数: void
*** 返回值:   QSqlRecord : 包含字段名的空记录
****************************************************************/
QSqlRecord DataBaseTable::emptyRecord()
{
    QSqlRecord tRecord;
    if (nullptr != mpTableModel)
    {
        tRecord = mpTableModel->record();
    }
    return tRecord;
}
/****************************************************************
*** 函数名:   addSingleRecord
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 添加一条记录
*** 输入参数: tRecord : 待添加的记录
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::addSingleRecord(const QSqlRecord& tRecord)
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(mAddRecordCmdHead);
    for (int i=0; i<tRecord.count(); i++)
    {
        switch (static_cast<QVariant::Type>(tRecord.field(i).value().type()))
        {
        case QVariant::String:
            query.bindValue(QString(":"+tRecord.field(i).name()), tRecord.field(i).value().toString());
            break;

        case QVariant::Int:
            query.bindValue(QString(":"+tRecord.field(i).name()), tRecord.field(i).value().toInt());
            break;

        default:
            break;
        }
    }

    QMutexLocker tLocker(&mDBMutex);
    bRes = query.exec();
    tLocker.unlock();

    if (bRes)
    {
        mbModelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"AddSingleRecord failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   addManyRecords
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 添加多条记录
*** 输入参数: tRecords : 待添加的记录
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::addManyRecords(const QQueue<QSqlRecord>& tRecords)
{
    bool bRes = false;
    QSqlRecord tRecord;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(mAddRecordCmdHead);
    foreach (tRecord, tRecords)
    {
        for (int i=0; i<tRecord.count(); i++)
        {
            switch (static_cast<int>(tRecord.field(i).value().type()))
            {
            case QVariant::String:
                query.bindValue(QString(":"+tRecord.field(i).name()), tRecord.field(i).value().toString());
                break;

            case QVariant::Int:
                query.bindValue(QString(":"+tRecord.field(i).name()), tRecord.field(i).value().toInt());
                break;

            default:
                qDebug()<<tRecord.field(i).value().type();
                break;
            }
        }

        QMutexLocker tLocker(&mDBMutex);
        bRes = query.exec();
        tLocker.unlock();
    }
    if (bRes)
    {
        mbModelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"AddManyRecords failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   deleteSpecifiedRecord
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 删除指定条件的记录
*** 输入参数: strConstraint : 删除条件
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::deleteSpecifiedRecord(const QString strConstraint)
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("DELETE from " + mStrTableName + " WHERE %1").arg(strConstraint));
    bRes = query.exec();
    if (bRes)
    {
        mbModelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"DeleteSpecifiedRecord failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   clear
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 删除全部记录
*** 输入参数: void
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::clear()
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare( QString("DELETE from " + mStrTableName));
    bRes = query.exec();
    if (bRes)
    {
        mbModelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"Clear failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   updateField
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 更新记录的某一字段
*** 输入参数: strSet : 待更新的值   strConstraint : 条件
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::updateField(const QString strSet, const QString strConstraint)
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("UPDATE " + mStrTableName + " SET %1 WHERE %2").arg(strSet).arg(strConstraint));
    bRes = query.exec();
    if (bRes)
    {
        mbModelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"UpdateField failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   queryAllRecords
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取全部记录
*** 输入参数: RecordQueue : 获取到的记录
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::queryAllRecords(QList<QSqlRecord> &RecordQueue)
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("SELECT * FROM " + mStrTableName));
    bRes = query.exec();
    if (bRes)
    {
        while(query.next())
        {
            RecordQueue<<query.record();
        }
    }
    else
    {
        qDebug()<<"GetAllRecords failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   querySpecifiedRecords
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 获取指定条件记录
*** 输入参数: RecordQueue : 获取到的记录  strConstraint : 条件
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::querySpecifiedRecords(QList<QSqlRecord> &RecordQueue, const QString strConstraint)
{
    bool bRes = false;
    QSqlQuery query(QSqlDatabase::database());
    query.prepare(QString("SELECT * FROM " + mStrTableName + " WHERE %1;").arg(strConstraint));
    QMutexLocker tLocker(&mDBMutex);
    bRes = query.exec();
    tLocker.unlock();
    if (bRes)
    {
        while(query.next())
        {
            RecordQueue<<query.record();;
        }
    }
    else
    {
        qDebug()<<"GetSpecifiedRecords failed! Reason: "<<query.lastError();
    }
    return bRes;
}
/****************************************************************
*** 函数名:   existField
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 判断某字段是否存在
*** 输入参数: tField : 字段
*** 输出参数: void
*** 返回值:   bool 执行结果  true : success   false : failed
****************************************************************/
bool DataBaseTable::existField(const QSqlField tField)
{
    bool bRes = false;
    QList<QSqlRecord> tRecordsQueue;
    querySpecifiedRecords(tRecordsQueue, QString("%1 = '%2'").arg(tField.name()).arg(tField.value().toString()));
    if(tRecordsQueue.count() != 0)
    {
        bRes = true;
    }
    return bRes;
}

void DataBaseTable::initTableRecords()
{

}

QString DataBaseTable::tableName() const
{
    return mStrTableName;
}
