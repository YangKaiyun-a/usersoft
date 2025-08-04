/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   devlogmng.h
 * 内容简述: 日志管理类
 * 文件历史:
 * Author   zmj   create   2021/07/28
 ******************************************************/
#ifndef LOGMNG_H
#define LOGMNG_H

#include <QDateTime>
#include <QSqlDatabase>
#include "errorlogtable.h"
#include "operatelogtable.h"
#include "testlogtable.h"

//获取单例指针宏
#define dLOGMNG (LogMng::instance())

class LogMng : public QObject
{
    Q_OBJECT

public:
    enum eLogType{
        eERROR_LOG = 0,
        eOPERATE_LOG,
        eTEST_LOG
    };

public:
    //获取单例指针
    static LogMng *instance();

    void initDataBase();

    //获取日志数据表模型
    QSqlTableModel* tableModel(eLogType);

    /*获取日志条数*/
    //获取全部条数
    int counts(eLogType tType);
    //获取指定条件的条数
    int specifiedCounts(eLogType tType, const QString strConstraint);

    /*日志保存*/
    //保存错误日志
    void saveErrorLog(const QString strInfo, const QString strCode = "", const QString strLevel = "");
    //保存操作日志
    void saveOprtLog(const QString strAccount, const QString strAction, const QString strMark = "");
    //保存实验数据
    void saveTestLog(const QString strAccount, const QString strSampleNum, const QString strScheme);

    /*清除日志*/
    void clear(eLogType tType);
    //清除全部日志
    void clearAllLog();
    //清除全部过期日志
    void clearExpiredLog();
    //清除指定的日志
    void clearSpecifiedLog(eLogType tType, const QString strConstraint);

    //更新记录的某字段数据
    void updateFiled(eLogType tType, const QString strSet, const QString strConstraint);

private:
    LogMng(QObject *parent = nullptr);
    ~LogMng();

private:
    //初始化数据库表
    void initTables();
    //清除过期的错误日志
    void clearExpiredErrorLog();
    //清除过期的操作日志
    void clearExpiredOprtLog();
    //清除过期的实验记录
    void clearExpiredTestLog();

signals:
    //需要更新操作日志模型
    void sigUpdateOprtModel();
    //需要更新错误日志模型
    void sigUpdateErrorModel();
    //需要更新实验日志模型
    void sigUpdateTestModel();

private:
    //错误日志表
    ErrorLogTable *mpErrorTable;
    //操作日志表
    OperateLogTable *mpOperatrTable;
    //实验日志表
    TestLogTable *mpTestTable;
};

#endif // LOGMNG_H
