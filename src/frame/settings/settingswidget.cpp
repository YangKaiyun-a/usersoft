#include "settingswidget.h"
#include "ui_settingswidget.h"
#include "sysparamwidget.h"
#include "modifysecretwidget.h"
#include "application.h"
#include "devinfo.h"
#include "data/define.h"
#include "application.h"

#include <QGraphicsOpacityEffect>
#include <QMenu>

SettingsWidget::SettingsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SettingsWidget)
{
    ui->setupUi(this);
    init();
}

SettingsWidget::~SettingsWidget()
{
    delete ui;
}

void SettingsWidget::onUserChanged()
{
    //管理员权限显示详细信息按钮
 //   if(isFactoryOrDevAuthority())
//    {
//        ui->btnRunningParam->show();
//        ui->btnRunningParam->setChecked(true);
 //       ui->settingMainStackWidget->setCurrentIndex(Running_Param);
//    }else
//    {
      //  ui->btnRunningParam->hide();
//        ui->btnVersionInfo->setChecked(true);
//        ui->settingMainStackWidget->setCurrentWidget(m_devInfo);
 //   }

    //系统参数权限
//    if(isAuthority(AUTHORITY_CHECKADMIN | AUTHORITY_OPERATOR))
//    {
//        ui->btnSysParam->hide();
//    }else
//    {
//        ui->btnSysParam->show();
//    }
}

void SettingsWidget::init()
{
    initWidget();
    initControl();
}

void SettingsWidget::initControl()
{
    initMenu();
}

void SettingsWidget::initWidget()
{
    m_schemeWidget = new SchemeManagerWidget();
    ui->settingMainStackWidget->addWidget(m_schemeWidget);

    m_sysWidget = new SysParamWidget();
    ui->settingMainStackWidget->addWidget(m_sysWidget);

    connect(hApp->m_sigmanager, &SignalManager::updateFilterTime, m_sysWidget, &SysParamWidget::onFilterAccumulationTime);

    m_modifyWidget = new ChangePasswordWidget();
    ui->settingMainStackWidget->addWidget(m_modifyWidget);

    m_devInfo = new DevInfo();
    ui->settingMainStackWidget->addWidget(m_devInfo);

    //登录用户发生改变后修改权限
    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,&SettingsWidget::onUserChanged);
}

void SettingsWidget::initMenu()
{
    QMenu* menu = new QMenu(this);
    QAction* exportParam = new QAction(menu);
    QAction* importParam = new QAction(menu);
    QAction* detailParam = new QAction(menu);
    exportParam->setText("导出运行参数");
    exportParam->setProperty("MenuID",Id_Export_Running_Param);
    importParam->setText("导入运行参数");
    importParam->setProperty("MenuID",Id_Import_Running_Param);
    detailParam->setText("详细参数");
    detailParam->setProperty("MenuID",Id_Detail_Settings);
    QObject::connect(menu,SIGNAL(triggered(QAction*)),this,SLOT(OnMenuTriggered(QAction*)));
    menu->addAction(exportParam);
    menu->addAction(importParam);
    menu->addAction(detailParam);
}

void SettingsWidget::on_btnSysParam_clicked()
{
    m_sysWidget->updateView();
    ui->settingMainStackWidget->setCurrentWidget(m_sysWidget);
}

void SettingsWidget::on_btnUserManager_clicked()
{
    m_modifyWidget->EnterDlgBefore();
    ui->settingMainStackWidget->setCurrentWidget(m_modifyWidget);
}

void SettingsWidget::on_btnVersionInfo_clicked()
{
    m_devInfo->updateMachineId();
    ui->settingMainStackWidget->setCurrentWidget(m_devInfo);
}

void SettingsWidget::OnMenuTriggered(QAction *action)
{
    const int id = action->property("MenuID").toInt();
    switch (id) {
    case Id_Export_Running_Param:
        break;
    case Id_Import_Running_Param:
        break;
    default:
        break;
    }
}

void SettingsWidget::setInitialWidget()
{
    ui->btnVersionInfo->setChecked(true);
    ui->settingMainStackWidget->setCurrentWidget(m_devInfo);
    m_devInfo->updateMachineId();
}

void SettingsWidget::on_btnSchemeManager_clicked()
{
    m_schemeWidget->EnterDlgBefore();
    ui->settingMainStackWidget->setCurrentWidget(m_schemeWidget);
}
