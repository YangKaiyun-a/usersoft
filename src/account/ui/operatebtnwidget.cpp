/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   operatebtnwidget.cpp
 * 内容简述: 用户管理按钮控件
 * 文件历史:
 * Author   zmj   create   2021/08/01
 ******************************************************/
#include "operatebtnwidget.h"
#include "ui_operatebtnwidget.h"

OperateBtnWidget::OperateBtnWidget(AccountSign &account, QWidget *parent) :
    QWidget(parent),
    mAccount(account),
    ui(new Ui::OperateBtnWidget)
{
    ui->setupUi(this);
    initWgtUI(account.authority);
}

OperateBtnWidget::~OperateBtnWidget()
{
    delete ui;
}
/****************************************************************
*** 函数名:  getCurClickedBtn
*** 创建时间: 2021/08/01
*** 创建人:   zmj
*** 函数说明: 获取当前点击的按钮
*** 输入参数: void
*** 输出参数: void
*** 返回值:   OperateBtnWidget::eBtnFunctionType : 当前点击按钮的枚举
****************************************************************/
OperateBtnWidget::eBtnFunctionType OperateBtnWidget::getCurClickedBtn()
{
    //注意:只响应一次按钮状态
    eBtnFunctionType tSign = meCurClickedBtn;
    meCurClickedBtn = eMaxBtnSign;
    return tSign;
}
/****************************************************************
*** 函数名:  getCurAccount
*** 创建时间: 2021/08/01
*** 创建人:   zmj
*** 函数说明: 获取控件所在行的用户名
*** 输入参数: void
*** 输出参数: void
*** 返回值:   QString : 用户名称
****************************************************************/
QString OperateBtnWidget::getCurAccount() const
{
    return mAccount.strAccount;
}
/****************************************************************
*** 函数名:  eventFilter
*** 创建时间: 2021/08/01
*** 创建人:   zmj
*** 函数说明: 事件过滤器，将鼠标按下事件交给父对象处理
*** 输入参数: void
*** 输出参数: void
*** 返回值:   watch : 被过滤对象   event : 事件
****************************************************************/
bool OperateBtnWidget::eventFilter(QObject *watch, QEvent *event)
{
    //鼠标按下
    if (event->type() == QEvent::MouseButtonPress)
    {
        //将左键单击事件交给tableWidget处理
        QMouseEvent *tMouseEvent = (QMouseEvent *)event;
        if (tMouseEvent->button() == Qt::LeftButton)
        {
            QPushButton *Btn = (QPushButton *)watch;
            if (nullptr != Btn)
            {
                if (ui->UserChangeBtn == Btn)
                {
                    meCurClickedBtn = eCHANGE;
                }
                else if (ui->UserDeleteBtn == Btn)
                {
                    meCurClickedBtn = eDELETE;
                }
                else
                {
                    meCurClickedBtn = eMaxBtnSign;
                }
                return QWidget::event(event);
            }
        }
    }

    return false;
}
/****************************************************************
*** 函数名:  initWgtUI
*** 创建时间: 2021/08/01
*** 创建人:   zmj
*** 函数说明: 初始化界面
*** 输入参数: strAccount : 用户所在行的账户名
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void OperateBtnWidget::initWgtUI(eAccountPermission perm)
{
    //操作员进入不了账户信息页面
    switch (perm) {
    //除了操作员外都可以删除修改操作员信息
    case AUTHORITY_OPERATOR:
        break;

    case AUTHORITY_CHECKADMIN:
    case AUTHORITY_ADMIN:
        //管理员不可以重置管理员密码
        if(isAuthority(AUTHORITY_ADMIN | AUTHORITY_CHECKADMIN))
            ui->UserChangeBtn->hide();
        ui->UserDeleteBtn->hide();
        break;

    case AUTHORITY_HUGO:
    case AUTHORITY_HCSCI:
        ui->UserDeleteBtn->hide();
        ui->UserChangeBtn->hide();
        break;

    default:
        break;
    }

    meCurClickedBtn = eMaxBtnSign;
    //安装过滤器，将鼠标点击事件交给父对象处理
    ui->UserChangeBtn->installEventFilter(this);
    ui->UserDeleteBtn->installEventFilter(this);
}
