/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   accounttable.cpp
 * 内容简述: 用户信息表
 * 文件历史:
 * Author   zmj   create   2021/06/15
 ******************************************************/
#ifndef ACCOUNTTABLE_H
#define ACCOUNTTABLE_H

#include "databasetable.h"
#include <QCryptographicHash>

const QByteArray DEFAULT_PASSWORD = "111111";

class AccountTable: public DataBaseTable
{

public:
    explicit AccountTable(QObject *parent = nullptr);
    ~AccountTable();
    //初始化去参数
    void initTableParam() override;
    //初始化模型
    void initTableModel() override;
    //初始化记录
    void initTableRecords() override;
};

#endif // ACCOUNTTABLE_H
