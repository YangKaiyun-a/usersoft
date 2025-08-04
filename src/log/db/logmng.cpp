/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   devlogmng.cpp
 * 内容简述: 日志管理类
 * 文件历史:
 * Author   zmj   create   2021/07/28
 ******************************************************/
#include "logmng.h"
//故障日志、操作日志、运行日志保存时间(单位: 月)
const int SAVE_DATE_MONTH = 12;
/****************************************************************
*** 函数名:   instance
*** 创建时间: 2021/05/10
*** 创建人:   zmj
*** 函数说明: 获取单例指针
*** 输入参数: void
*** 输出参数: void
*** 返回值:   LogMng * : 单例指针
****************************************************************/
LogMng *LogMng::instance()
{
    static LogMng instance;
    return &instance;
}

void LogMng::initDataBase()
{
    //初始化数据库资源

    //初始化表
    initTables();
}

QSqlTableModel *LogMng::tableModel(LogMng::eLogType type)
{
    QSqlTableModel *tableModel = nullptr;
    switch (type) {
    case eERROR_LOG:
        tableModel = mpErrorTable->tableModel();
        break;

    case eOPERATE_LOG:
        tableModel = mpOperatrTable->tableModel();
        break;

    case eTEST_LOG:
        tableModel = mpTestTable->tableModel();
        break;

    default:
        break;
    }

    return tableModel;
}

int LogMng::counts(LogMng::eLogType type)
{
    int iCount = -1;
    switch (type) {
    case eERROR_LOG:
        iCount = mpErrorTable->counts();
        break;

    case eOPERATE_LOG:
        iCount = mpOperatrTable->counts();
        break;

    case eTEST_LOG:
        iCount = mpTestTable->counts();
        break;

    default:
        break;
    }

    return iCount;
}

int LogMng::specifiedCounts(LogMng::eLogType type, const QString strConstraint)
{
    int iCount = -1;
    switch (type) {
    case eERROR_LOG:
        iCount = mpErrorTable->specifiedCounts(strConstraint);
        break;

    case eOPERATE_LOG:
        iCount = mpOperatrTable->specifiedCounts(strConstraint);
        break;

    case eTEST_LOG:
        iCount = mpTestTable->specifiedCounts(strConstraint);
        break;

    default:
        break;
    }

    return iCount;
}
/****************************************************************
*** 函数名:   saveErrorLog
*** 创建时间: 2021/07/28
*** 创建人:   zmj
*** 函数说明: 保存错误日志
*** 输入参数: strInfo : 错误信息  strCode : 错误码  strType : 错误类型
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void LogMng::saveErrorLog(const QString strInfo, const QString strCode, const QString strLevel)
{
    //清除超过一年的数据，再覆盖保存
    //clearExpiredErrorLog();
    QSqlRecord tRecord = mpErrorTable->emptyRecord();
    tRecord.setValue("DateTime", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    tRecord.setValue("ErrorCode", strCode);
    tRecord.setValue("ErrorInfo", strInfo);
    tRecord.setValue("ErrorLevel", strLevel);

    if (mpErrorTable->addSingleRecord(tRecord))
    {
        Q_EMIT sigUpdateErrorModel();
    }
}
/****************************************************************
*** 函数名:   saveOprtLog
*** 创建时间: 2021/07/28
*** 创建人:   zmj
*** 函数说明: 保存操纵日志
*** 输入参数: strAction : 操作信息  strMark : 备注
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void LogMng::saveOprtLog(const QString strAccount, const QString strAction, const QString strMark)
{
    //清除超过一年的数据，再覆盖保存
    //clearExpiredOprtLog();
    QSqlRecord tRecord = mpOperatrTable->emptyRecord();
    tRecord.setValue("DateTime", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    tRecord.setValue("Operator", strAccount);
    tRecord.setValue("Action", strAction);
    tRecord.setValue("Remarks", strMark);

    if (mpOperatrTable->addSingleRecord(tRecord))
    {
        Q_EMIT sigUpdateOprtModel();
    }
}
/****************************************************************
*** 函数名:   saveTestLog
*** 创建时间: 2021/07/28
*** 创建人:   zmj
*** 函数说明: 保存实验结果
*** 输入参数: strNum : 样本数  strScheme : 方案
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void LogMng::saveTestLog(const QString strName, const QString strSampleNum, const QString strScheme)
{
    //清除超过一年的数据，再覆盖保存
    //clearExpiredTestLog();
    QSqlRecord tRecord = mpTestTable->emptyRecord();
    tRecord.setValue("DateTime", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    tRecord.setValue("Operator", strName);
    tRecord.setValue("Scheme", strScheme);
    tRecord.setValue("Sample", strSampleNum);

    if (mpTestTable->addSingleRecord(tRecord))
    {
        Q_EMIT sigUpdateTestModel();
    }
}

void LogMng::clear(LogMng::eLogType type)
{
    switch (type) {
    case eERROR_LOG:
        mpErrorTable->clear();
        break;

    case eOPERATE_LOG:
        mpOperatrTable->clear();
        break;

    case eTEST_LOG:
        mpTestTable->clear();
        break;

    default:
        break;
    }
}

void LogMng::clearAllLog()
{
    mpErrorTable->clear();
    mpOperatrTable->clear();
    mpTestTable->clear();
}



/****************************************************************
*** 函数名:   clearExpiredLog
*** 创建时间: 2021/07/28
*** 创建人:   zmj
*** 函数说明: 清除过期日志
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void LogMng::clearExpiredLog()
{
    //清理过期操作、故障、运行日志
    clearExpiredOprtLog();
    clearExpiredErrorLog();
    clearExpiredTestLog();
}
/****************************************************************
*** 函数名:   clearSpecifiedLog
*** 创建时间: 2021/07/28
*** 创建人:   zmj
*** 函数说明: 清除指定条件日志
*** 输入参数: tType : 日志类型  strConstraint : 指定条件
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void LogMng::clearSpecifiedLog(LogMng::eLogType type, const QString strConstraint)
{
    switch (type) {
    case eERROR_LOG:
        mpErrorTable->deleteSpecifiedRecord(strConstraint);
        break;

    case eOPERATE_LOG:
        mpOperatrTable->deleteSpecifiedRecord(strConstraint);
        break;

    case eTEST_LOG:
        mpTestTable->deleteSpecifiedRecord(strConstraint);
        break;

    default:
        break;
    }
}

LogMng::LogMng(QObject *parent)
{
    Q_UNUSED(parent)

    mpErrorTable = nullptr;
    mpOperatrTable = nullptr;
    mpTestTable = nullptr;
}

LogMng::~LogMng()
{

}

void LogMng::initTables()
{
    mpErrorTable = new ErrorLogTable(this);
    if (!QSqlDatabase::database().tables().contains(mpErrorTable->tableName()))
        mpErrorTable->creatTable();

    mpErrorTable->initTableModel();

    mpOperatrTable = new OperateLogTable(this);
    if (!QSqlDatabase::database().tables().contains(mpOperatrTable->tableName()))
        mpOperatrTable->creatTable();

    mpOperatrTable->initTableModel();

    mpTestTable = new TestLogTable(this);
    if (!QSqlDatabase::database().tables().contains(mpTestTable->tableName()))
        mpTestTable->creatTable();

    mpTestTable->initTableModel();
}

void LogMng::clearExpiredErrorLog()
{
    QString strConstraint =  QString("DateTime < '%1'").arg(QDate::currentDate().addMonths(-SAVE_DATE_MONTH).toString("yyyy-MM-dd"));
    mpErrorTable->deleteSpecifiedRecord(strConstraint);
}

void LogMng::clearExpiredOprtLog()
{
    QString strConstraint =  QString("DateTime < '%1'").arg(QDate::currentDate().addMonths(-SAVE_DATE_MONTH).toString("yyyy-MM-dd"));
    mpOperatrTable->deleteSpecifiedRecord(strConstraint);
}

void LogMng::clearExpiredTestLog()
{
    QString strConstraint =  QString("DateTime < '%1'").arg(QDate::currentDate().addMonths(-SAVE_DATE_MONTH).toString("yyyy-MM-dd"));
    mpTestTable->deleteSpecifiedRecord(strConstraint);
}
