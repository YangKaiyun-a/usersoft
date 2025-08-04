/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: operatormng.h
 * 内容简述: 添加新用户界面
 * 文件历史:
 * Author   zmj   create   2021/07/30
 ******************************************************/
#ifndef ADDACCOUNTDIALOG_H
#define ADDACCOUNTDIALOG_H

#include "../db/accountmng.h"
#include <QDialog>
#include <QValidator>

namespace Ui {
class AddAccountDialog;
}

class AddAccountDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddAccountDialog(QWidget *parent = nullptr);
    ~AddAccountDialog();

public:
    //获取当前添加的用户(外部接口)
    const AccountSign& GetAddUser();

private:
    //初始化添加用户界面
    void initAddUserDlgUI();

private slots:
    //确认按钮
    void on_OkBtn_clicked();
    //取消按钮
    void on_CancelBtn_clicked();
    //账户输入框文本改变
    void on_AccountLEdit_textChanged(const QString &arg1);

private:
    QValidator    *mpAccountValidator;
    //添加的用户信息
    AccountSign   mAddAccount;
    Ui::AddAccountDialog *ui;
};

#endif // ADDACCOUNTDIALOG_H
