/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   accounttable.h
 * 内容简述: 用户信息的表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#include "accounttable.h"
#include "accountdef.h"
#include "application.h"
#include "define.h"

AccountTable::AccountTable(QObject *parent)
    :DataBaseTable(parent)
{
    initTableParam();
}

AccountTable::~AccountTable()
{
    deleteLater();
}
/****************************************************************
*** 函数名:  initTableParam
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 初始化参数
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void AccountTable::initTableParam()
{
    mStrTableName = QString("AccountTable");
    mAddRecordCmdHead = QString(
                        "INSERT INTO " + mStrTableName +
                        "(Account, Password, Authority, MemoryPs)"
                        " VALUES (:Account, :Password, :Authority, :MemoryPs)");
    mStrCreatTableCmd = QString(
                        "CREATE TABLE IF NOT EXISTS " + mStrTableName +
                        " ("
                        "Account         TEXT    PRIMARY KEY, "
                        "Password        TEXT    NULL, "
                        "Authority       int    NULL, "
                        "MemoryPs        int    NULL "
                        ")");
}
/****************************************************************
*** 函数名:  initTableModel
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 初始化模型
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void AccountTable::initTableModel()
{
    if(mpTableModel != nullptr)
    {
        mpTableModel->clear();
    }
    mpTableModel = new QSqlTableModel(this, QSqlDatabase::database());
    mpTableModel->setTable(mStrTableName);
    //设置模型提交策略，手动提交
    mpTableModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    //填充模型数据
    if (!mpTableModel->select())
    {
        qDebug()<<QString("Fill model %1 data failed").arg(mStrTableName)<<mpTableModel->lastError();
    }
}
/****************************************************************
*** 函数名:  initTableRecords
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 初始化记录
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void AccountTable::initTableRecords()
{
    QQueue<QSqlRecord> tRecords;
    QSqlRecord tRecord;

    tRecord.insert(0, QSqlField("Account", QVariant::String));
    tRecord.insert(1, QSqlField("Password", QVariant::String));
    tRecord.insert(2, QSqlField("Authority", QVariant::String));
    tRecord.insert(3, QSqlField("MemoryPs", QVariant::String));

    tRecord.setValue("Account", "Hcsci");
    tRecord.setValue("Password", QCryptographicHash::hash(QByteArray(DEFAULT_PASSWORD), QCryptographicHash::Md5).toHex().constData());
    tRecord.setValue("Authority", AUTHORITY_HCSCI);
    tRecord.setValue("MemoryPs", eUN_MEMORY);
    tRecords.enqueue(tRecord);

    QString company = hApp->m_setter->sysValue("company","name").toString();
    if(company == HUGO)
    {
        tRecord.setValue("Account", "HUGO");
        tRecord.setValue("Password", QCryptographicHash::hash(QByteArray(DEFAULT_PASSWORD), QCryptographicHash::Md5).toHex().constData());
        tRecord.setValue("Authority", AUTHORITY_HUGO);
        tRecord.setValue("MemoryPs", eUN_MEMORY);
        tRecords.enqueue(tRecord);
    }

    tRecord.setValue("Account", "Admin");
    tRecord.setValue("Password", QCryptographicHash::hash(QByteArray(DEFAULT_PASSWORD), QCryptographicHash::Md5).toHex().constData());
    tRecord.setValue("Authority", AUTHORITY_ADMIN);
    tRecord.setValue("MemoryPs", eUN_MEMORY);
    tRecords.enqueue(tRecord);

    tRecord.setValue("Account", "Administrator");
    tRecord.setValue("Password", QCryptographicHash::hash(QByteArray("Administrator"), QCryptographicHash::Md5).toHex().constData());
    tRecord.setValue("Authority", AUTHORITY_CHECKADMIN);
    tRecord.setValue("MemoryPs", eUN_MEMORY);
    tRecords.enqueue(tRecord);

    addManyRecords(tRecords);
}
