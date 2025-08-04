/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: usermngwnd.cpp
 * 内容简述: 用户信息界面
 * 文件历史:
 * Author   zmj   create   2021/07/01
 ******************************************************/
#include "accountmngerwidget.h"
#include "ui_accountmngerwidget.h"
#include "operatebtnwidget.h"
#include "addaccountdialog.h"
#include "hcentertablecontent.h"
#include "hpromptnormaldlg.h"
#include "hcscitoolkits/dialog/messagedialog.h"

const int USER_SHOW_PAGE_NUM = 10;
AccountMngerWidget::AccountMngerWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AccountMngerWidget)
{
    ui->setupUi(this);
    initRes();
    initUI();
}

AccountMngerWidget::~AccountMngerWidget()
{
    delete ui;
}

void AccountMngerWidget::EnterDlgBefore()
{
    updateModel("");
    initTableView();
}
//****************************************************************
// 函数名:   initUserDlgUI
// 创建时间: 2021/07/01
// 创建人:   zmj
// 函数说明： 初始化界面
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void AccountMngerWidget::initUI()
{
    setAttribute(Qt::WA_StyledBackground);
    ui->UserAddBtn->setObjectName("grayBtn");
    ui->ResetBtn->setObjectName("grayBtn");
    ui->QuitBtn->setObjectName("grayBtn");
    ui->UserLowerBtn->setObjectName("blueBtn");
    ui->UserUpperBtn->setObjectName("grayBtn");
    ui->ClearAllOperatorBtn->setObjectName("grayBtn");

    ui->UserTbWgt->setColumnWidth(0, 330);
    ui->UserTbWgt->setColumnWidth(1, 390);
    ui->UserTbWgt->setColumnWidth(2, 285);
    ui->UserTbWgt->setColumnWidth(3, 666);
    ui->UserTbWgt->horizontalHeader()->setMinimumHeight(50);
    ui->UserTbWgt->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->UserTbWgt->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    ui->UserTbWgt->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->UserTbWgt->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->UserTbWgt->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->UserTbWgt->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->UserTbWgt->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->UserTbWgt->setAlternatingRowColors(true);
    //处理重置密码、删除的信号槽
    connect(ui->UserTbWgt, SIGNAL(cellClicked(int, int)), this, SLOT(slotCellClicked(int, int)));

    QRegularExpression regx("[a-zA-Z0-9\u4e00-\u9fa5]+$");
    mpAccountValidator = new QRegularExpressionValidator(regx, this);
    ui->UserLEdit->setValidator(mpAccountValidator);

    EnterDlgBefore();
}
//****************************************************************
// 函数名:   initUserDlgRes
// 创建时间: 2021/07/01
// 创建人:   zmj
// 函数说明： 初始化资源
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void AccountMngerWidget::initRes()
{
    mpTableModel = dOPERATORMNG->tableModel();
    miPageIndex    = -1;
    miPageMaxIndex = 0;
}
//****************************************************************
// 函数名:   setTurnPageBtnEnable
// 创建时间: 2021/07/01
// 创建人:   zmj
// 函数说明： 设置翻页按钮使能
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void AccountMngerWidget::setTurnPageBtnEnable()
{
    //设置翻页按钮
    int iRecordCount = mpTableModel->rowCount();
    miPageMaxIndex = iRecordCount / USER_SHOW_PAGE_NUM;

    if (0 == (iRecordCount / USER_SHOW_PAGE_NUM)) {
        ui->UserLowerBtn->setEnabled(false);
    } else {
        if (iRecordCount != USER_SHOW_PAGE_NUM) {
            ui->UserLowerBtn->setEnabled(true);
        } else {
            ui->UserLowerBtn->setEnabled(false);
        }
    }

    if (0 == miPageIndex)
        ui->UserUpperBtn->setEnabled(false);
}

void AccountMngerWidget::initTableView()
{
    //设置翻页标志
    miPageIndex = 0;
    //更新View
    updateView(0, USER_SHOW_PAGE_NUM);
    //设置翻页按钮使能
    setTurnPageBtnEnable();
    //设置显示页
    updateShowPage(miPageIndex, miPageMaxIndex);
}

void AccountMngerWidget::updateView(int iBegin, int iEnd)
{
    //清空列表
    if (ui->UserTbWgt->rowCount() != 0) {
        ui->UserTbWgt->clearContents();
        ui->UserTbWgt->setRowCount(0);
    }

    //获取样本数据
    QList<QSqlRecord> tRecords;
    QSqlRecord tRecord;
    while (iBegin != iEnd) {
        tRecord = mpTableModel->record(iBegin);
        if (!tRecord.isNull(0)) {
            tRecords<<tRecord;
        }
        iBegin++;
    }

    if (0 == tRecords.size())
        return;

    //非厂家权限，则无法看到厂家账户
    if (!isFactoryAuthority()) {
        foreach (auto record, tRecords) {
            eAccountPermission authority = static_cast<eAccountPermission>(record.value(2).toUInt());
            if (containAuthority(AUTHORITY_HCSCI | AUTHORITY_HUGO,authority)) {
                tRecords.removeOne(record);
            }
        }
    }

    //型检管理员，则无法型检外得权限
    if (isAuthority(AUTHORITY_CHECKADMIN)) {
        foreach (auto record, tRecords) {
            eAccountPermission authority = static_cast<eAccountPermission>(record.value(2).toUInt());
            if (nonContainAuthority(AUTHORITY_CHECKADMIN | AUTHORITY_OPERATOR,authority)) {
                tRecords.removeOne(record);
            }
        }
    }

    //予果厂商无法看到瀚辰账户信息
    if(isAuthority(AUTHORITY_HUGO))
    {
        foreach (auto record, tRecords) {
            eAccountPermission authority = static_cast<eAccountPermission>(record.value(2).toUInt());
            if (containAuthority(AUTHORITY_HCSCI,authority)) {
                tRecords.removeOne(record);
            }
        }
    }

    //只有厂家才能看到一键清除按钮
    if(isAuthority(AUTHORITY_HCSCI))
        ui->ClearAllOperatorBtn->show();
    else
        ui->ClearAllOperatorBtn->hide();

    //填充样本列表
    AccountSign tSign;
    ui->UserTbWgt->setRowCount(tRecords.size());
    for (int iRow = 0; iRow < tRecords.size(); ++iRow)
    {
        tRecord = tRecords.at(tRecords.size() - iRow - 1);
        formatAccountSign(tRecord, tSign);
        ui->UserTbWgt->setItem(iRow, 0, new HTbWgtItemCenter(tSign.strAccount));
        ui->UserTbWgt->setItem(iRow, 1, new HTbWgtItemCenter("********"));
        ui->UserTbWgt->setItem(iRow, 2, new HTbWgtItemCenter(formatAuthToString(tSign.authority)));
        ui->UserTbWgt->setCellWidget(iRow, 3, new OperateBtnWidget(tSign, ui->UserTbWgt));
    }
}

void AccountMngerWidget::updateModel(QString strFilter)
{
    if (!strFilter.isEmpty()) {
        mpTableModel->setFilter(QString("Account like '%%1%' ").arg(strFilter));
    } else {
        mpTableModel->setFilter(strFilter);
    }

    mpTableModel->select();
    while (mpTableModel->canFetchMore()) {
        mpTableModel->fetchMore();
    }
}

void AccountMngerWidget::updateShowPage(int iCurPage, int iMaxPage)
{
    ui->PageLb->setText(QString("第 %1 页  共计 %2 页").arg(++iCurPage).arg(++iMaxPage));
}

void AccountMngerWidget::formatAccountSign(QSqlRecord& record, AccountSign& tSign)
{
    tSign.strAccount = record.value(0).toString();
    tSign.authority = static_cast<eAccountPermission>(record.value(2).toInt());
    tSign.memoryPs = record.value(3).toInt() == 1 ? eMEMORY : eUN_MEMORY;
}

QString AccountMngerWidget::formatAuthToString(eAccountPermission perm)
{
    QString strAuth = "";

    switch (perm) {
    case AUTHORITY_OPERATOR:
        strAuth = "操作员";
        break;

    case AUTHORITY_CHECKADMIN:
    case AUTHORITY_ADMIN:
        strAuth = "管理员";
        break;

    case AUTHORITY_HCSCI:
        strAuth = "厂家";
        break;
    case AUTHORITY_HUGO:
        strAuth = "维护";
        break;

    case AUTHORITY_DEV:
        strAuth = "研发";
        break;
    default:
        qDebug() << "error authority:" << perm;
        break;
    }

    return strAuth;
}
//****************************************************************
// 函数名:   slotCellClicked
// 创建时间: 2021/07/01
// 创建人:   zmj
// 函数说明： 处理重置密码、删除的槽
// 输入参数： iRow : 点击的行  iCol : 点击列
// 输出参数： void
// 返回值 :  void
//****************************************************************
void AccountMngerWidget::slotCellClicked(int iRow, int iCol)
{
    OperateBtnWidget *tWgt = (OperateBtnWidget* )(ui->UserTbWgt->cellWidget(iRow, iCol));

    if (nullptr == tWgt)
        return;

    OperateBtnWidget::eBtnFunctionType tSign = tWgt->getCurClickedBtn();
    QString strAccount = tWgt->getCurAccount();
    //删除用户
    if (OperateBtnWidget::eDELETE == tSign) {
        HPromptNormalDlg *tDlg = new HPromptNormalDlg(this, "警告", QString("请确认是否删除账户: %1？").arg(tWgt->getCurAccount()), BothBtn);
        if (tDlg->exec() == QDialog::DialogCode::Accepted) {
            if (dOPERATORMNG->deleteAccount(strAccount)) {
                ui->UserTbWgt->removeRow(iRow);
                delete tWgt;
                tWgt = nullptr;
            }
        }
    } else if (OperateBtnWidget::eCHANGE == tSign) {
        //重置密码
        HPromptNormalDlg *tDlg = new HPromptNormalDlg(this, "警告", "请确认是否重置该用户密码？", BothBtn);
        if (tDlg->exec() == QDialog::DialogCode::Accepted) {
            dOPERATORMNG->resetAccountPsw(strAccount);
            dOPERATORMNG->updateMemoryPsw(strAccount, 0);
            tDlg = new HPromptNormalDlg(this, "提示", QString("账户: %1 的密码已重置为: %2，\n请及时登录修改密码！")
                                        .arg(tWgt->getCurAccount()).arg(QString(DEFAULT_PASSWORD)));
            tDlg->exec();
        }
    }
}
void AccountMngerWidget::on_UserAddBtn_clicked()
{
    AddAccountDialog* tUserDlg = new AddAccountDialog(this);
    connect(tUserDlg, &AddAccountDialog::finished, this, [=](int iCode){
        if (QDialog::DialogCode::Accepted == iCode) {
            updateModel("");
            setTurnPageBtnEnable();

            int iPage = mpTableModel->rowCount() / USER_SHOW_PAGE_NUM;
            if (0 == (mpTableModel->rowCount() % USER_SHOW_PAGE_NUM)) {
                updateView((iPage-1)*USER_SHOW_PAGE_NUM, iPage*USER_SHOW_PAGE_NUM);
            } else {
                updateView(iPage*USER_SHOW_PAGE_NUM, (iPage+1)*USER_SHOW_PAGE_NUM);
            }
            //更新显示页
            updateShowPage(miPageMaxIndex, miPageMaxIndex);
            //清空查询控件的显示
            ui->UserLEdit->clear();
        }
    });

    tUserDlg->exec();
}

void AccountMngerWidget::on_UserQueryBtn_clicked()
{
    updateModel(ui->UserLEdit->text());
    initTableView();
}

void AccountMngerWidget::on_UserLowerBtn_clicked()
{
    if (miPageIndex < miPageMaxIndex) {
        ++miPageIndex;
        int iTemp = miPageIndex * USER_SHOW_PAGE_NUM;
        updateView(iTemp, (iTemp + USER_SHOW_PAGE_NUM));

        //设置翻页按钮使能
        if (!ui->UserUpperBtn->isEnabled())
            ui->UserUpperBtn->setEnabled(true);

        if (miPageIndex == miPageMaxIndex)
            ui->UserLowerBtn->setEnabled(false);

        updateShowPage(miPageIndex, miPageMaxIndex);
    }
}

void AccountMngerWidget::on_UserUpperBtn_clicked()
{
    if (miPageIndex > 0) {
        --miPageIndex;
        int iTemp = miPageIndex * USER_SHOW_PAGE_NUM;
        updateView(iTemp, (iTemp + USER_SHOW_PAGE_NUM));

        //设置翻页按钮使能
        if (!ui->UserLowerBtn->isEnabled())
            ui->UserLowerBtn->setEnabled(true);

        if (0 == miPageIndex)
            ui->UserUpperBtn->setEnabled(false);

        updateShowPage(miPageIndex, miPageMaxIndex);
    }
}

void AccountMngerWidget::on_ResetBtn_clicked()
{
    HPromptNormalDlg *tDlg = new HPromptNormalDlg(this, "警告", "恢复出厂设置将删除全部操作员，\n重置管理员密码，\n请问是否继续？", BothBtn);
    if (tDlg->exec() == QDialog::DialogCode::Accepted) {
        dOPERATORMNG->resetAccount();
        updateModel("");
        initTableView();
    }
}

void AccountMngerWidget::on_QuitBtn_clicked()
{
    hide();
}

void AccountMngerWidget::on_ClearAllOperatorBtn_clicked()
{
    if(dOPERATORMNG->isExistOperatorAccount(static_cast<int>(AUTHORITY_OPERATOR)))
    {
        if(dOPERATORMNG->deleteOperatorAccount(static_cast<int>(AUTHORITY_OPERATOR)))
        {
            EnterDlgBefore();
            MessageDialog dlg("已删除所有操作员帐户");
            dlg.exec();
        }
    }
    else
    {
        MessageDialog dlg("当前不存在操作员帐户");
        dlg.exec();
    }
}
