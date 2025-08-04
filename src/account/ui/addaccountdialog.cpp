/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: operatormng.cpp
 * 内容简述: 添加新用户界面
 * 文件历史:
 * Author   zmj   create   2021/07/30
 ******************************************************/
#include "addaccountdialog.h"
#include "ui_addaccountdialog.h"

#include <QStyledItemDelegate>
#include <QRegularExpressionValidator>

const QString OPERATOR = "操作员";

AddAccountDialog::AddAccountDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddAccountDialog)
{
    ui->setupUi(this);
    initAddUserDlgUI();
}

AddAccountDialog::~AddAccountDialog()
{
    delete ui;
}
//****************************************************************
// 函数名:   GetAddUser
// 创建时间: 2021/07/30
// 创建人:   zmj
// 函数说明： 获取当前添加的用户(外部接口)
// 输入参数： void
// 输出参数： void
// 返回值 :  tAccountSign  用户信息
//****************************************************************
const AccountSign& AddAccountDialog::GetAddUser()
{
    return mAddAccount;
}
//****************************************************************
// 函数名:   initAddUserDlgUI
// 创建时间: 2021/07/30
// 创建人:   zmj
// 函数说明： 初始化添加用户界面
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void AddAccountDialog::initAddUserDlgUI()
{
    ui->CancelBtn->setObjectName("grayBtn");
    ui->OkBtn->setObjectName("blueBtn");
    //设置界面关闭自动释放界面资源
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlag(Qt::FramelessWindowHint);

    QStyledItemDelegate *delegate = new QStyledItemDelegate();
    ui->cmbAuthority ->setItemDelegate(delegate);

    //只能新增操作员
    ui->cmbAuthority->addItem("操作员",AUTHORITY_OPERATOR);

    QRegularExpression regx("[a-zA-Z0-9\u4e00-\u9fa5]+$");
    mpAccountValidator = new QRegularExpressionValidator(regx, this);
    ui->AccountLEdit->setValidator(mpAccountValidator);
}

void AddAccountDialog::on_CancelBtn_clicked()
{
    reject();
}

void AddAccountDialog::on_AccountLEdit_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)
    ui->AddUserPromptLb->clear();
}

void AddAccountDialog::on_OkBtn_clicked()
{
    QString strAccount = ui->AccountLEdit->text();
    if (strAccount.isEmpty())
    {
        ui->AddUserPromptLb->setText("账户不能为空！");
        return;
    }
    if (dOPERATORMNG->isExistAccount(strAccount))
    {
        ui->AddUserPromptLb->setText("账户已存在！");
        return;
    }
    mAddAccount.strAccount = strAccount;
    //由于需求只能新增操作员和管理员，其他权限为预设权限
    mAddAccount.authority = static_cast<eAccountPermission>(ui->cmbAuthority->currentData().toInt());
    //保存新用户至数据库 注意:密码为默认密码
    dOPERATORMNG->addAccount(mAddAccount);
    accept();
}
