/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  errorlogtable.cpp
 * 内容简述: 错误日志表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#include "errorlogtable.h"

ErrorLogTable::ErrorLogTable(QObject *parent):
    DataBaseTable(parent)
{
    initTableParam();
}

ErrorLogTable::~ErrorLogTable()
{
    deleteLater();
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
void ErrorLogTable::initTableModel()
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
        qDebug()<<QString("fill model %1 data failed").arg(mStrTableName);
    }
    //模型数据排序
    mpTableModel->setSort(mpTableModel->fieldIndex("DateTime"), Qt::DescendingOrder);
    mbModelNeedUpdate = false;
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
void ErrorLogTable::initTableParam()
{
    mStrTableName = QString("ErrorLogTable");
    mAddRecordCmdHead = QString(
                        "INSERT INTO " + mStrTableName +
                        " (DateTime, ErrorCode, ErrorLevel, ErrorInfo)"
                        " VALUES(:DateTime, :ErrorCode, :ErrorLevel, :ErrorInfo)");
    mStrCreatTableCmd = QString(
                        "CREATE TABLE IF NOT EXISTS " + mStrTableName +
                        " ("
                        "DateTime    QDateTime   NULL,"
                        "ErrorCode   VARCHAR     NULL,"
                        "ErrorLevel  VARCHAR     NULL,"
                        "ErrorInfo   VARCHAR     NULL"
                        ")");
}
