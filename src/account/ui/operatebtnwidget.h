/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   operatebtnwidget.h
 * 内容简述: 用户管理按钮控件
 * 文件历史:
 * Author   zmj   create   2021/08/01
 ******************************************************/
#ifndef OPERATEBTNWIDGET_H
#define OPERATEBTNWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QMouseEvent>
#include "../db/accountmng.h"

namespace Ui {
class OperateBtnWidget;
}

class OperateBtnWidget : public QWidget
{
    Q_OBJECT

public:
    //界面按钮标记枚举
    enum eBtnFunctionType{
        eDELETE,
        eCHANGE,
        eMaxBtnSign
    };

public:
    explicit OperateBtnWidget(AccountSign&, QWidget *parent = nullptr);
    ~OperateBtnWidget();

public:
    //获取当前点击的按钮标记
    eBtnFunctionType getCurClickedBtn();
    //获取控件所在行的用户名
    QString getCurAccount() const;

protected:
    //事件过滤器
    bool eventFilter(QObject *w, QEvent *event) override;

private:
    //初始化控件
    void initWgtUI(eAccountPermission perm);

private:
    //按钮标记枚举
    eBtnFunctionType meCurClickedBtn;
    //账户信息
    AccountSign mAccount;
    Ui::OperateBtnWidget *ui;
};

#endif // OPERATEBTNWIDGET_H
