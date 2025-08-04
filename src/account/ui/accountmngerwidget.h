/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: usermngwnd.h
 * 内容简述: 用户信息界面
 * 文件历史:
 * Author   zmj   create   2021/07/01
 ******************************************************/
#ifndef ACCOUNTMNGERWIDGET_H
#define ACCOUNTMNGERWIDGET_H

#include "../db/accountmng.h"
#include <QScrollBar>
#include <QRegularExpressionValidator>
#include "accountdef.h"
namespace Ui {
class AccountMngerWidget;
}

class AccountMngerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AccountMngerWidget(QWidget *parent = nullptr);
    ~AccountMngerWidget();

    void EnterDlgBefore();
private:
    //初始化界面
    void initUI();
    //初始化资源
    void initRes();
    //设置列表翻页按钮使能状态
    void setTurnPageBtnEnable();
    //初始化列表
    void initTableView();
    //更新列表显示
    void updateView(int iBegin, int iEnd);
    //刷新模型
    void updateModel(QString strFilter = "");
    //设置显示页
    void updateShowPage(int iCurPage, int iMaxPage);
    //数据库记录转化为操作员的结构体
    inline void formatAccountSign(QSqlRecord& record, AccountSign& tSign);
    //权限转化为字符串
    inline QString formatAuthToString(eAccountPermission);
private slots:
    void on_UserAddBtn_clicked();
    void on_UserQueryBtn_clicked();
    void on_UserLowerBtn_clicked();
    void on_UserUpperBtn_clicked();

private slots:
    //处理重置密码、删除的槽
    void slotCellClicked(int, int);
    void on_ResetBtn_clicked();
    void on_QuitBtn_clicked();

    void on_ClearAllOperatorBtn_clicked();

private:
    QSqlTableModel *mpTableModel;
    QValidator *mpAccountValidator;
    //列表翻页，标记列表显示页
    int miPageIndex;
    //列表翻页，显示的最大页数
    int miPageMaxIndex;
    Ui::AccountMngerWidget *ui;
};

#endif // ACCOUNTMNGERWIDGET_H
