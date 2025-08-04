#include "calibrationwidget.h"
#include "ui_calibrationwidget.h"
#include "calibrationdebug/calibrationchambertable.h"
#include "calibrationdebug/consumableparamwidget.h"
#include "calibrationdebug/coldstoragewidget.h"
#include "calibrationdebug/heatsealwidget.h"
#include "calibrationdebug/moveliquidwidget.h"
#include "calibrationdebug/shakewidget.h"
#include "calibrationdebug/pcrwidget.h"
#include "calibrationdebug/otherwidget.h"
#include "calibrationdebug/transportwdiget.h"
#include "calibrationdebug/stackwidget.h"

#include <QMenu>
#include <QScrollArea>

CalibrationWidget::CalibrationWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CalibrationWidget)
{
    ui->setupUi(this);
    init();
}

CalibrationWidget::~CalibrationWidget()
{
    delete ui;
}

/*-----------------------------------------------------------------
* @函数名称         OnMenuTriggered
* @创建时间         2022/03/18
* @创建人           shuwenzhi
* @函数说明         菜单处理函数
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void CalibrationWidget::OnMenuTriggered(QAction *action)
{
    const int id = action->property("MenuID").toInt();
    switch (id) {
    case Id_Export_Calibration_Param:
        break;
    case Id_Import_Calibration_Param:
        break;
    case Id_Consum_Calibration_param:
        ui->CalibrationDebugStack->setCurrentWidget(m_consumable);
        break;
    default:
        break;
    }
}

void CalibrationWidget::init()
{
    //设置tab按钮样式
    ui->btnShock->setObjectName("settingblueBtn");
    ui->btnMoveLiquid->setObjectName("settingblueBtn");
    ui->btnColdStorage->setObjectName("settingblueBtn");
    ui->btnShock->setObjectName("settingblueBtn");
    ui->btnStack->setObjectName("settingblueBtn");
    ui->btnTransporrt->setObjectName("settingblueBtn");
    ui->btnMachineArm->setObjectName("settingblueBtn");
    ui->btnHeadSealing->setObjectName("settingblueBtn");
    ui->btnPCR->setObjectName("settingblueBtn");
    ui->btnOther->setObjectName("settingblueBtn");

    //初始化界面和菜单那
    initStackWidget();
    initMenu();

    //设置按钮图标
    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void CalibrationWidget::initStackWidget()
{
    m_table = new CalibrationChamberTable ();
    ui->CalibrationDebugStack->addWidget(m_table);
    ui->CalibrationDebugStack->setObjectName("contentWidget");

    m_consumable = new ConsumableParamWidget ();
    ui->CalibrationDebugStack->addWidget(m_consumable);

    m_MoveLiquid = new MoveLiquidWidget();
    ui->CalibrationDebugStack->addWidget(m_MoveLiquid);

    m_ColdStorage = new ColdStorageWidget();
    ui->CalibrationDebugStack->addWidget(m_ColdStorage);

    m_shake = new ShakeWidget();
    ui->CalibrationDebugStack->addWidget(m_shake);

    m_HeatSeal = new HeatSealWidget();
    ui->CalibrationDebugStack->addWidget(m_HeatSeal);

    m_PCRScroll = new QScrollArea();
    m_PCRScroll->setObjectName("contentWidget");
    PCRWidget* pcr = new PCRWidget();
    pcr->setObjectName("contentWidget");
    m_PCRScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_PCRScroll->setWidget(pcr);
    ui->CalibrationDebugStack->addWidget(m_PCRScroll);

    m_other = new OtherWidget();
    ui->CalibrationDebugStack->addWidget(m_other);

    m_transportWidget = new TransportWdiget();
    ui->CalibrationDebugStack->addWidget(m_transportWidget);

    m_stack = new StackWidget();
    ui->CalibrationDebugStack->addWidget(m_stack);

    ui->CalibrationDebugStack->setCurrentWidget(m_ColdStorage);
}

/*-----------------------------------------------------------------
* @函数名称         initMenu
* @创建时间         2022/03/18
* @创建人           shuwenzhi
* @函数说明         初始化菜单
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void CalibrationWidget::initMenu()
{
    QMenu* menu = new QMenu(this);
    menu->setFixedWidth(ui->btnOtherOperation->width());
    QAction* exportParam = new QAction(menu);
    QAction* importParam = new QAction(menu);
    QAction* consumParam = new QAction(menu);
    exportParam->setText("导出校准参数");
    exportParam->setProperty("MenuID",Id_Export_Calibration_Param);
    importParam->setText("导入校准参数");
    importParam->setProperty("MenuID",Id_Import_Calibration_Param);
    consumParam->setText("耗材参数");
    consumParam->setProperty("MenuID",Id_Consum_Calibration_param);
    QObject::connect(menu,SIGNAL(triggered(QAction*)),this,SLOT(OnMenuTriggered(QAction*)));
    menu->addAction(exportParam);
    menu->addAction(importParam);
    menu->addAction(consumParam);
    ui->btnOtherOperation->setMenu(menu);
}

void CalibrationWidget::on_btnMoveLiquid_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_MoveLiquid);
}

void CalibrationWidget::on_btnColdStorage_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_ColdStorage);
}

void CalibrationWidget::on_btnShock_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_shake);
}

void CalibrationWidget::on_btnHeadSealing_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_HeatSeal);
}

void CalibrationWidget::on_btnPCR_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_PCRScroll);
}

void CalibrationWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

void CalibrationWidget::on_btnOther_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_other);
}

void CalibrationWidget::on_btnMachineArm_clicked()
{
    m_table->switchChamber(1);
    ui->CalibrationDebugStack->setCurrentWidget(m_table);
}

void CalibrationWidget::on_btnStack_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_stack);
}

void CalibrationWidget::on_btnTransporrt_clicked()
{
    ui->CalibrationDebugStack->setCurrentWidget(m_transportWidget);
}
