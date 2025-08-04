/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  testlogtable.h
 * 内容简述: 实验结果表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#ifndef TESTLOGTABLE_H
#define TESTLOGTABLE_H

#include "../../account/db/databasetable.h"

class TestLogTable : public DataBaseTable
{
public:
    explicit TestLogTable(QObject *parent = nullptr);
    ~TestLogTable();
    //初始化参数
    void initTableParam() override;
    //初始化模型
    void initTableModel() override;
};

#endif // TESTLOGTABLE_H
