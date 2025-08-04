#include "ultravioletrayingwidget.h"
#include "ui_ultravioletrayingwidget.h"
#include "application.h"
#include "utils/mqttcommunication.h"
#include "parsemessageinfo.h"
#include "log/db/logmng.h"
#include "account/db/accountmng.h"

#include <QTimer>

const int PREPARE_TIME = 30;

UltravioletRayingWidget::UltravioletRayingWidget(UV::Param* param,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UltravioletRayingWidget),m_param(param)
{
    ui->setupUi(this);
    m_timer = new QTimer(this);
    m_timerRaying = new QTimer(this);
    m_timer->setInterval(1000);
    m_sec = PREPARE_TIME;
    ui->btnStop->setObjectName("blueBtn");
    ui->labRemainingTimes->hide();
    connect(m_timer,SIGNAL(timeout()),this,SLOT(timeout()));
    connect(m_timerRaying,SIGNAL(timeout()),this,SLOT(onTimerOutRaying()));
    connect(this,SIGNAL(finishRaying()),this,SLOT(onFinished()));
}

UltravioletRayingWidget::~UltravioletRayingWidget()
{
    delete ui;
}

void UltravioletRayingWidget::timeout()
{
    if(0 == m_sec)//倒计时结束开始照射
    {
        m_timer->stop();
        m_timerRaying->start();
        m_state = Raying;
        QString execStr = ParseInstance.createUVControlStr(1,m_param->cavitys);
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_UVLIGHT,execStr.toUtf8());
        ui->btnStop->setText("结束照射");
        ui->labSec->setText("紫外照射中");
        ui->labRemainingTimes->show();
    }else
    {
        m_sec--;
        QString text = QString("%1秒后将启动紫外照射").arg(m_sec);
        ui->labSec->setText(text);
    }
}

/*-----------------------------------------------------------------
* @函数名称         onTimerOutRaying
* @创建时间         2022/03/04
* @创建人           shuwenzhi
* @函数说明         结束紫外照射
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void UltravioletRayingWidget::onTimerOutRaying()
{
    m_min--;
    if(m_min <= 0)
    {
        shutdownRaying();
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"紫外照射完成");
    }
    else
    {
        QString text = QString("紫外照射剩余时间：%1 min").arg(m_min);
        ui->labRemainingTimes->setText(text);
    }
}

/*-----------------------------------------------------------------
* @函数名称         onFinished
* @创建时间         2022/03/03
* @创建人           shuwenzhi
* @函数说明         照射完成
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void UltravioletRayingWidget::onFinished()
{
    ui->labTip->hide();
    ui->btnStop->setText("关闭");
    ui->labSec->setText("紫外照射完成");
}

/*-----------------------------------------------------------------
* @函数名称         startTimer
* @创建时间         2022/03/03
* @创建人           shuwenzhi
* @函数说明         开始定时器倒计时，进入准备状态
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void UltravioletRayingWidget::startTimer()
{
    initRemainingime();
    m_sec = m_param->preDuration;
    QString text = QString("%1秒后将启动紫外照射").arg(m_sec);
    ui->labSec->setText(text);
    m_timer->start();
    m_state = Prepare;
}

int UltravioletRayingWidget::sec() const
{
    return m_sec;
}

void UltravioletRayingWidget::setSec(int sec)
{
    m_sec = sec;
}

void UltravioletRayingWidget::on_btnStop_clicked()
{
    if(Raying == m_state)
    {
        shutdownRaying();
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"终止紫外照射");
    }else if(Finish == m_state)
    {
        Q_EMIT finished();
    }else if(Prepare==m_state)
    {
        m_timer->stop();
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"取消紫外照射");
        Q_EMIT cancel();
    }
}

void UltravioletRayingWidget::initRemainingime()
{
    m_timerRaying->setInterval(60*1000);    // 1分钟触发一次
    m_min = m_param->UVduration;
    QString text = QString("紫外照射剩余时间：%1 min").arg(m_min);
    ui->labRemainingTimes->setText(text);
}

void UltravioletRayingWidget::shutdownRaying()
{
    m_state = Finish;
    ui->labRemainingTimes->hide();
    m_timerRaying->stop();
    QString execStr = ParseInstance.createUVControlStr(0,m_param->cavitys);
    MqttCommunication::instance().publishMessage(MACHINE_CONTROL_UVLIGHT,execStr.toUtf8());
    Q_EMIT finishRaying();
}
