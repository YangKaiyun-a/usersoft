#ifndef LOGSWIDGET_H
#define LOGSWIDGET_H

#include "../db/logmng.h"
#include "errorlogwidget.h"
#include "operatelogwidget.h"
#include "testlogwidget.h"

namespace Ui {
class LogsWidget;
}

class LogsWidget : public QWidget
{
    Q_OBJECT

public:

public:
    explicit LogsWidget(QWidget *parent = nullptr);
    ~LogsWidget();

    void EnterDlgBefore();
signals:
    void clearSlopOver(LogMng::eLogType type,QSqlTableModel*);//发送需要清理的日志

private slots:
    void on_TestLogBtn_clicked();
    void on_OperateLogBtn_clicked();
    void on_ErrorLogBtn_clicked();
    void on_ClearLogBtn_clicked();
    void on_ExportLogBtn_clicked();
    void on_btnReturnHome_clicked();
    void onSlopOverLogJudge();

private:
    void initDataRes();
    void initUI();
    void clearSlopOverLog(LogMng::eLogType type,int count); //删除超越限制最早的日志
    bool exportUpperLog();
    bool exportMiddleLog();

private:
    ErrorLogWidget *mpErrorWidget;
    OperateLogWidget *mpOperateWidget;
    TestLogWidget *mpTestWidget;
    Ui::LogsWidget *ui;
};

#endif // LOGSWIDGET_H
