/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  operatelogtable.cpp
 * 内容简述: 操作日志表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#include "operatelogtable.h"

OperateLogTable::OperateLogTable(QObject *parent)
    :DataBaseTable(parent)
{
    initTableParam();
}

OperateLogTable::~OperateLogTable()
{
    deleteLater();
}
/****************************************************************
*** 函数名:   initTableModel
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 初始化模型
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void OperateLogTable::initTableModel()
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
    //排序
    mpTableModel->setSort(mpTableModel->fieldIndex("DateTime"),Qt::DescendingOrder);
    mbModelNeedUpdate = false;
}
/****************************************************************
*** 函数名:   initTableParam
*** 创建时间: 2021/06/15
*** 创建人:   zmj
*** 函数说明: 初始化参数
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void OperateLogTable::initTableParam()
{
    mStrTableName = QString("OperateLogTable");
    mAddRecordCmdHead = QString(
                        "INSERT INTO " + mStrTableName +
                        " (DateTime, Operator, Action, Remarks)"
                        " VALUES(:DateTime, :Operator, :Action, :Remarks)");
    mStrCreatTableCmd = QString(
                        "CREATE TABLE IF NOT EXISTS "+ mStrTableName +
                        " ("
                        "DateTime    QDateTime     NULL,"
                        "Operator    VARCHAR       NULL,"
                        "Action      VARCHAR       NULL,"
                        "Remarks     VARCHAR       NULL"
                        ");");
}
