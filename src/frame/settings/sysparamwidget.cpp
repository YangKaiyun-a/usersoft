#include "sysparamwidget.h"
#include "ui_sysparamwidget.h"
#include "dbmanager.h"
#include "data/define.h"
#include "application.h"
#include "global.h"
#include "sysparam/consumewidget.h"
#include "account/db/accountmng.h"
#include "utils/mqttcommunication.h"

#include <QProcess>

//秒转化成小时
#define SECS_TO_HOURS 3600

SysParamWidget::SysParamWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SysParamWidget)
{
    ui->setupUi(this);
    init();
}

SysParamWidget::~SysParamWidget()
{
    delete ui;
}

void SysParamWidget::updateView()
{
    SysParamConfiguration config  = DBManager::instance()->getSysParam();
    //过滤器更换周期
    ui->spinReplacePeriod->setValue(config.filter.replacementPeriod);
    QDateTime filterDateTime = QDateTime::fromString(config.filter.installationTime,"yyyy/MM/dd hh:mm:ss");
    //过滤器安装时间
    ui->filterDateTime->setDateTime(filterDateTime);
    //过滤器累积时长
    ui->labAddDuiration->setText(QString::number(config.filter.totalUsageDuration));
    ui->swiOPenVoiceNotify->setChecked(config.soundAlert.enable);
    ui->swControlDuct->setChecked(config.controlDuct.enable);

    if(config.doorState.openDoorMode == 0)
        ui->radioAlwaysOpen->setChecked(true);
    else
        ui->radioLockWithRunning->setChecked(true);

    ui->spinExchangeAirDuration->setValue(config.shutdown.ventilationDuration);
    ui->spinUVRayingDurationBeforShutdown->setValue(config.shutdown.uvExposureDuration);
}

void SysParamWidget::onUpdateTime()
{
    //当修改系统时间时，系统时间不更新
    if(m_isDateEdit) return;
    QDateTime curdatetime = QDateTime::currentDateTime();
    QDate date = curdatetime.date();
    QTime time = curdatetime.time();
    ui->dateEdit->setDate(date);
    ui->timeEdit->setTime(time);
}

void SysParamWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

void SysParamWidget::on_btnSysTimeModify_clicked()
{
    setIsDateEdit(true);
}

/*-----------------------------------------------------------------
* @函数名称         init
* @创建时间         2022/03/01
* @创建人           shuwenzhi
* @函数说明         初始化也买你
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void SysParamWidget::init()
{
    //开启定时器更新系统时间
    connect(hApp->m_sigmanager,&SignalManager::updateSysTime,this,&SysParamWidget::onUpdateTime);

    ui->btnSysTimeModify->setObjectName("grayBtn");
    QString machineType = hApp->m_setter->sysValue("machine","type").toString();
    if(machineType == GL_Lite)
    {
        ui->labUVTime->hide();
        ui->spinUVRayingDurationBeforShutdown->hide();
    }
    ui->btnUpdateInstallFilterTime->setObjectName("grayBtn");
    ui->swiOPenVoiceNotify->setChecked(true);
    setIsDateEdit(false);

    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));

    updateView();

    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){

        //厂家可以看到负压系统和过滤器时长
        if(isFactoryAuthority())
        {
            ui->btnUpdateInstallFilterTime->show();
            ui->groupBoxDuct->show();
        }
        else
        {
            ui->btnUpdateInstallFilterTime->hide();
            ui->groupBoxDuct->hide();
        }
    });
}

/*-----------------------------------------------------------------
* @函数名称         updateDateTimeState
* @创建时间         2022/03/01
* @创建人           shuwenzhi
* @函数说明         改变时间控件可用状态
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void SysParamWidget::updateDateTimeState()
{
    ui->dateEdit->setEnabled(m_isDateEdit);
    ui->timeEdit->setEnabled(m_isDateEdit);
}

SysParamConfiguration SysParamWidget::getSysConfig()
{
    SysParamConfiguration config;
    //过滤器更换周期
    config.filter.replacementPeriod = ui->spinReplacePeriod->value();
    //过滤器安装时间
    config.filter.installationTime = ui->filterDateTime->dateTime().toString("yyyy/MM/dd hh:mm:ss");
    //过滤器累积使用时长
    config.filter.totalUsageDuration = ui->labAddDuiration->text().toULong();

    qDebug() << "过滤器累积时长：" << config.filter.totalUsageDuration << "h";

    config.soundAlert.enable = ui->swiOPenVoiceNotify->checked();
    config.controlDuct.enable = ui->swControlDuct->checked();
    config.shutdown.ventilationDuration = ui->spinExchangeAirDuration->value();
    config.shutdown.uvExposureDuration = ui->spinUVRayingDurationBeforShutdown->value();
    config.doorState.openDoorMode = ui->radioLockWithRunning->isChecked() ? 1 : 0;
    return config;
}

bool SysParamWidget::isDateEdit() const
{
    return m_isDateEdit;
}

void SysParamWidget::setIsDateEdit(bool isDateEdit)
{
    m_isDateEdit = isDateEdit;
    updateDateTimeState();
    if(m_isDateEdit)
    {
        ui->btnSysTimeModify->hide();
        ui->btnTimeConfirm->show();
        ui->btnTimeCancel->show();
    }else
    {
        ui->btnSysTimeModify->show();
        ui->btnTimeConfirm->hide();
        ui->btnTimeCancel->hide();
    }
}

void SysParamWidget::on_btnUpdateInstallFilterTime_clicked()
{
    QDateTime curdatetime = QDateTime::currentDateTime();
    ui->filterDateTime->setDateTime(curdatetime);

    ui->labAddDuiration->setText(QString("%1").arg(0));
}

void SysParamWidget::on_btnSave_clicked()
{
    if(ui->radioLockWithRunning->isChecked())
        Q_EMIT hApp->m_sigmanager->updateLockWithRunning(true);
    else
        Q_EMIT hApp->m_sigmanager->updateLockWithRunning(false);

    SysParamConfiguration config = getSysConfig();
    MessageDialog msg("");
    if(DBManager::instance()->saveSysParamConfiguration(config))
    {
        msg.setMsg("保存成功");
        msg.exec();

        //通知中位机重新读取数据库
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_MACHINEPARAM,QString::number(1).toUtf8());
    }
    else
    {
        msg.setMsg("保存失败，请检查网络连接！");
        msg.exec();
    }
}

//过滤器累计时间槽
void SysParamWidget::onFilterAccumulationTime(ulong useSeconds)
{
    qDebug() << "本次实验耗时：" << useSeconds << "s";

    //过滤器累计使用时长(s)
    ulong curSeconds = ui->labAddDuiration->text().toUInt() * 3600;

    // 总使用时长（s）= 过滤器累计使用时长(s) + 当前实验使用时长(s)
    ulong totalSeconds = curSeconds + useSeconds;

    //总使用时长（h）
    ulong hours = totalSeconds / 3600;

    //更新过滤器累积使用时长
    ui->labAddDuiration->setText(QString("%1").arg(hours));

    //保存到数据库
    SysParamConfiguration config = getSysConfig();
    if(!DBManager::instance()->saveSysParamConfiguration(config))
    {
        MessageDialog msg("更新过滤器时间失败，请检查数据库连接！");
        msg.exec();
    }
}

void SysParamWidget::on_btnTimeConfirm_clicked()
{
    if(m_isDateEdit)
    {
        QDateTime newTime;
        newTime.setDate(ui->dateEdit->date());
        newTime.setTime(ui->timeEdit->time());
        QString password = hApp->m_setter->sysValue("admin","pwd").toString();

        QString setDateTimeCommand = QString("/usr/bin/echo \"%1\" | /usr/bin/sudo -S date -s \"%2\"").arg(password).arg(newTime.toString(Qt::ISODate));
        QString setHwClockCommand = QString("/usr/bin/echo \"%1\" | /usr/bin/sudo -S hwclock --systohc").arg(password);

        QProcess process;

        // 设置系统时间
        process.start("/bin/sh", QStringList() << "-c" << setDateTimeCommand);
        process.waitForFinished();

        // 检查是否出错
        if (process.exitCode() != 0) {
            qDebug() << "Failed to set system time." << process.errorString();
        } else {
            qDebug() << "System time set successfully.";
        }

        // 将系统时间写入硬件时钟
        process.start("/bin/sh", QStringList() << "-c" << setHwClockCommand);
        process.waitForFinished();

        // 检查是否出错
        if (process.exitCode() != 0) {
            qDebug() << "Failed to set hardware clock.";
        } else {
            qDebug() << "Hardware clock set successfully.";
        }
    }
    setIsDateEdit(false);
}

void SysParamWidget::on_btnTimeCancel_clicked()
{
    setIsDateEdit(false);
}
