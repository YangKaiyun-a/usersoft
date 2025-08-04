#ifndef SCHEMETABLE_H
#define SCHEMETABLE_H

#include "schemedatabasetable.h"
#include <QCryptographicHash>

class SchemeTable : public SchemeDataBaseTable
{
public:
    explicit SchemeTable(QObject *parent = nullptr);
    ~SchemeTable();
    //初始化参数
    void initTableParam() override;
    //初始化模型
    void initTableModel() override;
    //初始化记录
    void initTableRecords() override;

signals:

};

#endif // SCHEMETABLE_H
