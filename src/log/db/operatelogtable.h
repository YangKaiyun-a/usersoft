/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  operatelogtable.h
 * 内容简述: 操作日志表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#ifndef OPERATELOGTABLE_H
#define OPERATELOGTABLE_H

#include "../../account/db/databasetable.h"

class OperateLogTable : public DataBaseTable
{
public:
    explicit OperateLogTable(QObject *parent = nullptr);
    ~OperateLogTable();
    //初始化参数
    void initTableParam() override;
    //初始化模型
    void initTableModel() override;
};

#endif // OPERATELOGTABLE_H
