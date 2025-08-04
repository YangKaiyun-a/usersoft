#include "changepasswordwidget.h"
#include "ui_changepasswordwidget.h"
#include "../db/accountmng.h"
#include "application.h"

ChangePasswordWidget::ChangePasswordWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChangePasswordWidget)
{
    ui->setupUi(this);
    initDataRes();
    initUI();

    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        EnterDlgBefore();
    });
}

ChangePasswordWidget::~ChangePasswordWidget()
{
    delete ui;
}

void ChangePasswordWidget::EnterDlgBefore()
{
    if (isAuthority(AUTHORITY_OPERATOR))
        ui->AccountMngerBtn->hide();
    else
        ui->AccountMngerBtn->show();

    if (nullptr != mpMangerWidget)
        mpMangerWidget->hide();

    clearShow();

    ui->AccountLb->setText(dOPERATORMNG->accountName());
}

void ChangePasswordWidget::initDataRes()
{
    dOPERATORMNG->initDataBase();
}

void ChangePasswordWidget::initUI()
{
    setAttribute(Qt::WA_StyledBackground);
    ui->AccountMngerBtn->setObjectName("grayBtn");
    ui->OprtChangeBtn->setObjectName("blueBtn");
    ui->OprtCancelBtn->setObjectName("grayBtn");

    //设置密码输入框样式
    ui->OriginPswLEdit->setEchoMode(QLineEdit::Password);
    ui->NewPswLEdit->setEchoMode(QLineEdit::Password);
    ui->ConfirmPswLEdit->setEchoMode(QLineEdit::Password);

    QRegularExpression regx("[a-zA-Z0-9\\p{P}\\p{S}]+$");
    mpPswValidator = new QRegularExpressionValidator(regx, this);
    ui->OriginPswLEdit->setValidator(mpPswValidator);
    ui->NewPswLEdit->setValidator(mpPswValidator);
    ui->ConfirmPswLEdit->setValidator(mpPswValidator);

    mpMangerWidget = nullptr;

    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void ChangePasswordWidget::clearShow()
{
    ui->OriginPswLEdit->clear();
    ui->NewPswLEdit->clear();
    ui->ConfirmPswLEdit->clear();
    ui->NewPswLb->clear();
    ui->OrgPswLb->clear();
    ui->ConfirmPswLb->clear();
}

void ChangePasswordWidget::on_OprtChangeBtn_clicked()
{
    bool bRes = true;
    QString strOrgPsw = ui->OriginPswLEdit->text();
    QString strNewPsw = ui->NewPswLEdit->text();
    QString strConfirmPsw = ui->ConfirmPswLEdit->text();

    //判断是否为空
    if (strOrgPsw.isEmpty())
    {
        bRes = false;
        ui->OrgPswLb->setText("旧密码为空！");
    }
    if (strNewPsw.isEmpty())
    {
        bRes = false;
        ui->NewPswLb->setText("新密码为空！");
    }
    if (strConfirmPsw.isEmpty())
    {
        bRes = false;
        ui->ConfirmPswLb->setText("确认密码为空！");
    }
    //判断密码字符数不能大于16位
    if (strNewPsw.size() > 16)
    {
        bRes = false;
        ui->NewPswLb->setText("新密码位数不能大于16位！");
    }
    if (strNewPsw.size() != strConfirmPsw.size())
    {
        bRes = false;
        ui->ConfirmPswLb->setText("确认密码与新密码位数不一致！");
    }

    if (!bRes)
    {
        return;
    }
    //判断新密码与确认密码是否一致
    if (strNewPsw != strConfirmPsw)
    {
        ui->ConfirmPswLb->setText("确认密码与新密码不一致！");
        return;
    }
    //转换成md5比较
    QString strMd5OrgPsw = QCryptographicHash::hash(strOrgPsw.toLocal8Bit(), QCryptographicHash::Md5).toHex().constData();
    if (strMd5OrgPsw != dOPERATORMNG->accountPassword())
    {
        ui->NewPswLb->setText("原始密码错误！");
        return;
    }
    //修改密码
    if (dOPERATORMNG->changeAccountPsw(strNewPsw))
    {
        ui->ConfirmPswLb->setText("密码修改成功！");
    }
}

void ChangePasswordWidget::on_OprtCancelBtn_clicked()
{
    clearShow();
}

void ChangePasswordWidget::on_OriginPswLEdit_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)
    //清理标签显示
    ui->NewPswLb->clear();
    ui->OrgPswLb->clear();
    ui->ConfirmPswLb->clear();
}

void ChangePasswordWidget::on_NewPswLEdit_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)
    //清理标签显示
    ui->NewPswLb->clear();
    ui->OrgPswLb->clear();
    ui->ConfirmPswLb->clear();
}

void ChangePasswordWidget::on_ConfirmPswLEdit_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)
    //清理标签显示
    ui->NewPswLb->clear();
    ui->OrgPswLb->clear();
    ui->ConfirmPswLb->clear();
}

void ChangePasswordWidget::on_AccountMngerBtn_clicked()
{
    if (nullptr == mpMangerWidget)
        mpMangerWidget = new AccountMngerWidget(this);

    mpMangerWidget->EnterDlgBefore();
    mpMangerWidget->move(9, 65);
    mpMangerWidget->show();
}

void ChangePasswordWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

AccountMngerWidget *ChangePasswordWidget::getMpMangerWidget() const
{
    return mpMangerWidget;
}

void ChangePasswordWidget::setMpMangerWidget(AccountMngerWidget *newMpMangerWidget)
{
    if (mpMangerWidget == newMpMangerWidget)
        return;
    mpMangerWidget = newMpMangerWidget;
    emit mpMangerWidgetChanged();
}

void ChangePasswordWidget::resetMpMangerWidget()
{
    setMpMangerWidget({}); // TODO: Adapt to use your actual default value
}
