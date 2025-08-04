#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "controller/dbmanager.h"
#include "loginwidget.h"
#include "mainwidget.h"
#include "checkwidget.h"
#include "application.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "account/db/accountmng.h"
#include "log/ui/operatelogwidget.h"

#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    init();
    showFullScreen();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init()
{
    //初始化登录页
    m_loginWgt = new LoginWidget();
    ui->mainStackWidget->addWidget(m_loginWgt);

    m_mainWgt = new MainWidget();
    ui->mainStackWidget->addWidget(m_mainWgt);

    //自检页面
    m_checkWgt = new CheckWidget();
    ui->mainStackWidget->addWidget(m_checkWgt);

    initConnect();

    ui->mainStackWidget->setCurrentWidget(m_checkWgt);

}

void MainWindow::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::login,this,[=](bool state){
        if(state)
        {
            //登陆成功后跳转至主页面
            ui->mainStackWidget->setCurrentWidget(m_mainWgt);

            //检查过滤器HEPA是否超过规定时间
            if(isHEPAOverDue1() || isHEPAOverDue2())
            {
                OptionDialog option("HEPA模块使用时长已超过更换周期，请联系厂家更换！如果不更换将无法保证设备的防污染效果。");
                option.setOkMessage("注销");
                option.setCancelMessage("忽略");
                if(QDialog::Accepted == option.exec())
                {
                    //点击注销后，返回到登陆页面
                    ui->mainStackWidget->setCurrentWidget(m_loginWgt);
                    m_loginWgt->clearPassWord();
                    return;
                }
            }
            //点击忽略后才显示方案弹窗
            QTimer::singleShot(500,[=](){
                Q_EMIT m_mainWgt->showLoadConsumeOption();
            });
        }
        else
        {
            //处理注销的逻辑
            m_loginWgt->onLoginOut();
            ui->mainStackWidget->setCurrentWidget(m_loginWgt);
        }
    });
    connect(m_loginWgt,&LoginWidget::shutDown,this,[=](){QCoreApplication::instance()->quit();});

    //复位完成后跳转至登录页面
    connect(hApp->m_sigmanager,&SignalManager::resetFinish,this,[=](){
        ui->mainStackWidget->setCurrentWidget(m_loginWgt);
    });
}

//比较 累积使用时长 与 过滤器更换周期
bool MainWindow::isHEPAOverDue1()
{
    SysParamConfiguration config  = DBManager::instance()->getSysParam();

    //累积使用时长(h)
    ulong hours = config.filter.totalUsageDuration;

    //过滤器更换周期（day)
    ulong replaceHour = config.filter.replacementPeriod * 24;

    if(hours > replaceHour)
        return true;

    return false;
}

//比较 当前时间 - 安装时间 与 更换周期
bool MainWindow::isHEPAOverDue2()
{
    SysParamConfiguration config  = DBManager::instance()->getSysParam();

    //安装时间
    QDateTime startTime = QDateTime::fromString(config.filter.installationTime, "yyyy/MM/dd hh:mm:ss");
    //当前时间
    QDateTime endTime = QDateTime::currentDateTime();
    //计算 当前时间-安装时间 的秒数差
    ulong seconds = startTime.secsTo(endTime);
    //更换周期
    ulong replaceSeconds = config.filter.replacementPeriod * 24 * 3600;

    if(seconds > replaceSeconds)
        return true;

    return false;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    OptionDialog dlg("是否确定退出软件？");
    dlg.setOkMessage("确定");
    dlg.setCancelMessage("取消");
    if(QDialog::Accepted == dlg.exec())
        event->accept();
    else
        event->ignore();
}

