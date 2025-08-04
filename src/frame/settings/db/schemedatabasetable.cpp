#include "schemedatabasetable.h"
#include "controller/dbmanager.h"

SchemeDataBaseTable::SchemeDataBaseTable(QObject *parent) : QObject(parent)
{

}

SchemeDataBaseTable::~SchemeDataBaseTable()
{
    deleteLater();
}

QString SchemeDataBaseTable::tableName() const
{
    return m_strTableName;
}

QSqlTableModel* SchemeDataBaseTable::tableModel() const
{
    return m_tableModel;
}

QSqlRecord SchemeDataBaseTable::emptyRecord()
{
    QSqlRecord tRecord;
    if (nullptr != m_tableModel)
    {
        tRecord = m_tableModel->record();
    }
    return tRecord;
}

int SchemeDataBaseTable::counts()
{
    int iNum = -1;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("select count(*) from public." + m_strTableName));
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

int SchemeDataBaseTable::specifiedCounts(const QString strConstraint)
{
    int iNum = -1;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("select count(*) from public." + m_strTableName + " WHERE %1;").arg(strConstraint));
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

bool SchemeDataBaseTable::addSingleRecord(const QSqlRecord& tRecord)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(m_addRecordCmdHead);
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

    QMutexLocker tLocker(&m_DBMutex);
    bRes = query.exec();
    tLocker.unlock();

    if (bRes)
    {
        m_modelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"AddSingleRecord failed! Reason: "<<query.lastError();
    }
    return bRes;
}

bool SchemeDataBaseTable::addManyRecords(const QQueue<QSqlRecord>& tRecords)
{
    bool bRes = false;
    QSqlRecord tRecord;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(m_addRecordCmdHead);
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

        QMutexLocker tLocker(&m_DBMutex);
        bRes = query.exec();
        tLocker.unlock();
    }
    if (bRes)
    {
        m_modelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"AddManyRecords failed! Reason: "<<query.lastError();
    }
    return bRes;
}

bool SchemeDataBaseTable::clear()
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare( QString("DELETE from public." + m_strTableName));
    bRes = query.exec();
    if (bRes)
    {
        m_modelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"Clear failed! Reason: "<<query.lastError();
    }
    return bRes;
}

bool SchemeDataBaseTable::deleteSpecifiedRecord(const QString strConstraint)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("DELETE from public." + m_strTableName + " WHERE sub_c_name = '%1'").arg(strConstraint));
    bRes = query.exec();
    if (bRes)
    {
        m_modelNeedUpdate = true;
    }
    else
    {
        qDebug() << "删除记录失败: " << query.lastError();
        qDebug() << "SQL：" << query.lastQuery();
    }
    return bRes;
}

bool SchemeDataBaseTable::deleteTableInformationRecord(const QString strConstraint)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("DELETE from public." + m_strTableName_2 + " WHERE sub_c_name = '%1'").arg(strConstraint));
    bRes = query.exec();
    if(!bRes)
    {
        qDebug() << "删除记录失败: " << query.lastError();
        qDebug() << "SQL：" << query.lastQuery();
    }
    return bRes;
}

bool SchemeDataBaseTable::updateField(const QString strSet, const QString strConstraint)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("UPDATE public." + m_strTableName + " SET %1 WHERE %2").arg(strSet).arg(strConstraint));
    bRes = query.exec();
    if (bRes)
    {
        m_modelNeedUpdate = true;
    }
    else
    {
        qDebug()<<"UpdateField failed! Reason: "<<query.lastError();
    }
    return bRes;
}

bool SchemeDataBaseTable::existField(const QSqlField tField)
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

bool SchemeDataBaseTable::queryAllRecords(QList<QSqlRecord> &RecordQueue)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("SELECT * FROM public." + m_strTableName));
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

bool SchemeDataBaseTable::querySpecifiedRecords(QList<QSqlRecord> &RecordQueue, const QString strConstraint)
{
    bool bRes = false;
    QSqlDatabase db = DBManager::instance()->getDataBaseForCurrentThread();
    QSqlQuery query(db);
    query.prepare(QString("SELECT * FROM public." + m_strTableName + " WHERE %1;").arg(strConstraint));
    QMutexLocker tLocker(&m_DBMutex);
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

void SchemeDataBaseTable::initTableRecords()
{

}
