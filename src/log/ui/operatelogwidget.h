/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: testresultwnd.h
 * 内容简述: 运行结果界面
 * 文件历史:
 * Author   zmj   create   2021/06/12
 ******************************************************/
#ifndef OPERATELOGWIDGET_H
#define OPERATELOGWIDGET_H

#include "../../account/ui/hpromptnormaldlg.h"
#include "hlogcheckbox.h"
#include "../db/logmng.h"
#include <QCalendarWidget>
#include <QFile>

namespace Ui {
class OperateLogWidget;
}

class OperateLogWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OperateLogWidget(QWidget *parent = nullptr);
    ~OperateLogWidget();
    //更新数据模型
    void updateModel(QString strFilter);
    void exportAllLog();
    void exportLogs(QFile *file, const QList<int> &rows);

public:
    //进入界面前的准备事务(公共接口)
    void EnterDlgBefore();

private:
    //初始化界面
    void initUI();
    //初始化资源，绑定信号槽
    void initRes();
    //更新样本列表显示数据
    void updateSampleTable(int iBeginRow, int iEndRow);
    //设置列表翻页按钮使能状态
    void setTurnPageBtnEnable();
    //更新日历显示时间
    void setShowDateTime();
    //设置日历挂件周末样式
    inline void setDateEditWeekendStyle(QCalendarWidget *calendarWidget1, QCalendarWidget * calendarWidget2 = nullptr);
    //设置显示页
    void updateShowPage(int iCurPage, int iMaxPage);

private slots:
    //处理样本列表复选框全选
    void slotSampleTbWgtAllChecked(bool);
    //设置表头全选状态
    void slotSetHeaderViewChecked(bool);

private slots:
    //查询按钮
    void on_LogSearchBtn_clicked();
    //样本表下一页按钮
    void on_LogLowerBtn_clicked();
    //样本表上一页按钮
    void on_LogUpperBtn_clicked();
    //导出按钮
    void on_LogExportBtn_clicked();

private:
    //样本列表翻页，显示页标记
    int miPageIndex;
    //样本列表翻页，最大显示页
    int miPageMaxIndex;
    //样本列表全选表头
    HeaderCheckbox *mpHeader;
    //样本数据模型
    QSqlTableModel *mpTableModel;
    Ui::OperateLogWidget *ui;
};

#endif // OPERATELOGWIDGET_H
