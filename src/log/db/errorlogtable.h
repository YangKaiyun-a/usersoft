/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  errorlogtable.h
 * 内容简述: 错误日志表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#ifndef ERRORLOGTABLE_H
#define ERRORLOGTABLE_H

#include "../../account/db/databasetable.h"

class ErrorLogTable : public DataBaseTable
{
public:
    explicit ErrorLogTable(QObject *parent = nullptr);
    ~ErrorLogTable();
    //初始化参数
    void initTableParam() override;
    //初始化模型
    void initTableModel() override;
};

#endif // ERRORLOGTABLE_H
