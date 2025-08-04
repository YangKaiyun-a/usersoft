#include "ultravioletsettingwidget.h"
#include "ui_ultravioletsettingwidget.h"
#include "log/db/logmng.h"
#include "account/db/accountmng.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "application.h"

UltravioletSettingWidget::UltravioletSettingWidget(UV::Param *param, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UltravioletSettingWidget),m_param(param)
{
    ui->setupUi(this);
    init();
}

UltravioletSettingWidget::UltravioletSettingWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UltravioletSettingWidget)
{
    ui->setupUi(this);
    init();
}

UltravioletSettingWidget::~UltravioletSettingWidget()
{
    delete ui;
}

void UltravioletSettingWidget::on_btnCancel_clicked()
{
    Q_EMIT cancel();
}

void UltravioletSettingWidget::init()
{
    ui->btnCancel->setObjectName("grayBtn");
    ui->btnStart->setObjectName("blueBtn");
}

bool UltravioletSettingWidget::isShouldCloseDoor()
{
    if(ui->cbxChamer1->isChecked() && gSensorState.chamber1DoorState.state)
        return true;
    if(ui->cbxChamer2->isChecked() && gSensorState.chamber3DoorState.state)
        return true;
    if(ui->cbxChamer3->isChecked() && gSensorState.chamber3DoorState.state)
        return true;
    return false;
}

int UltravioletSettingWidget::getSelctedDoors()
{ 
    int selectedDoors = 0;
    if(ui->cbxChamer1->isChecked())
        selectedDoors += UV::Cavity1;
    if(ui->cbxChamer2->isChecked())
        selectedDoors += UV::Cavity2;
    if(ui->cbxChamer3->isChecked())
        selectedDoors += UV::Cavity3;

    return selectedDoors;
}

//保存日志用
QString UltravioletSettingWidget::getSelectDoorsForUI()
{
    QString doors =0;
    if(ui->cbxChamer1->isChecked())
        doors += "腔室一";
    if(ui->cbxChamer2->isChecked())
        doors += "腔室二";
    if(ui->cbxChamer3->isChecked())
        doors += "腔室三";
    return doors;
}

void UltravioletSettingWidget::on_btnStart_clicked()
{
    if(!ui->cbxChamer1->isChecked() && !ui->cbxChamer2->isChecked() && !ui->cbxChamer3->isChecked())
    {
        MessageDialog dlg("请选择腔室");
        dlg.exec();
        return;
    }
    if(0 == ui->spinTimes->value()){
        MessageDialog dlg("照射时间不能为0");
        dlg.exec();
        return;
    }
    //判断是否需要照射的腔室所有门的状态都已经关闭了
    if(isShouldCloseDoor())
    {
        MessageDialog dlg("请关闭需要进行紫外照射的舱门");
        dlg.exec();
    }
    else
    {
        //setting param;
        m_param->preDuration = ui->spinPreTime->value();
        m_param->UVduration = ui->spinTimes->value();
        m_param->cavitys = getSelctedDoors();
        Q_EMIT startUlt();

        //保存日志
        QString logCavity = getSelectDoorsForUI();
        logCavity += QString("时间%1min").arg(ui->spinTimes->value());
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"开始紫外照射",logCavity);
    }
}
