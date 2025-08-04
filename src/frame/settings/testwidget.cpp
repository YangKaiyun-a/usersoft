#include "testwidget.h"
#include "ui_testwidget.h"
#include "test/chamber1movearmwidget.h"
#include "test/chamber2jawwidget.h"
#include "test/chamber3movearmwidget.h"
#include "test/othermudulewidget.h"
#include "application.h"

#include <QMenu>

TestWidget::TestWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TestWidget)
{
    ui->setupUi(this);
    init();
}

TestWidget::~TestWidget()
{
    delete ui;
}

void TestWidget::OnMenuTriggered(QAction *action)
{
    const int id = action->property("MenuID").toInt();
    switch (id) {
    case Id_Export_Calibration_Param:
        break;
    case Id_Import_Calibration_Param:
        break;
    default:
        break;
    }
}

void TestWidget::init()
{
    ui->btnChamber2Jaw->setObjectName("settingblueBtn");
    ui->btnOhterModule->setObjectName("settingblueBtn");
    ui->btnChamber1MoveLiquidArm->setObjectName("settingblueBtn");
    ui->btnChamber3MoveLiquidArm->setObjectName("settingblueBtn");

    initStackWidget();
    initMenu();

    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void TestWidget::initStackWidget()
{
    Chamber1MoveArmWidget* Chamber1MoveArm = new Chamber1MoveArmWidget();
    ui->testStack->addWidget(Chamber1MoveArm);

    Chamber2JawWidget* Chamber2Jaw = new Chamber2JawWidget();
    ui->testStack->addWidget(Chamber2Jaw);

    Chamber3MoveArmWidget* Chamber3MoveArm = new Chamber3MoveArmWidget();
    ui->testStack->addWidget(Chamber3MoveArm);

    OtherMuduleWidget* OtherMudule = new OtherMuduleWidget();
    ui->testStack->addWidget(OtherMudule);
}

void TestWidget::initMenu()
{
    QMenu* menu = new QMenu(this);
    menu->setFixedWidth(ui->btnOtherOperation->width());
    QAction* exportParam = new QAction(menu);
    QAction* importParam = new QAction(menu);
    exportParam->setText("导出校准参数");
    exportParam->setProperty("MenuID",Id_Export_Calibration_Param);
    importParam->setText("导入校准参数");
    importParam->setProperty("MenuID",Id_Import_Calibration_Param);
    QObject::connect(menu,SIGNAL(triggered(QAction*)),this,SLOT(OnMenuTriggered(QAction*)));
    menu->addAction(exportParam);
    menu->addAction(importParam);
    ui->btnOtherOperation->setMenu(menu);
}

void TestWidget::on_btnChamber1MoveLiquidArm_clicked()
{
    ui->testStack->setCurrentIndex(TestWidget::eCHAMBER1MOVELIQUIDARM);
}

void TestWidget::on_btnChamber2Jaw_clicked()
{
    ui->testStack->setCurrentIndex(TestWidget::eCHAMBER2JAW);
}

void TestWidget::on_btnChamber3MoveLiquidArm_clicked()
{
    ui->testStack->setCurrentIndex(TestWidget::eCHAMBER3MOVELIQUIDARM);
}

void TestWidget::on_btnOhterModule_clicked()
{
    ui->testStack->setCurrentIndex(TestWidget::eOTHERMODULE);
}

void TestWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}
