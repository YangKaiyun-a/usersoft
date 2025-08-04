#ifndef SCHEMEWMNG_H
#define SCHEMEWMNG_H

#include <QObject>
#include "schemetable.h"

#define dSCHEMEMNG (SchemeMng::instance())

class SchemeMng : public QObject
{
    Q_OBJECT
public:
    explicit SchemeMng(QObject *parent = nullptr);
    ~SchemeMng();
    void initDataBase();
    //初始化数据库表
    void initTables();
    //获取单例指针
    static SchemeMng *instance();
    //判断流程是否存在
    bool isExistScheme(const QString& subCName);
    //删除单个流程三
    bool deleteExistScheme(const QString& subCName);
    //获取数据模型
    QSqlTableModel *tableModel();


signals:

private:
    //表模型
    SchemeTable* m_schemeTable = nullptr;
    //需要更新
    bool m_needUpdate;

};

#endif // SCHEMEWMNG_H
