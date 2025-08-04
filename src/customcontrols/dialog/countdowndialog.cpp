#include "countdowndialog.h"
#include "ui_countdowndialog.h"
#include <QTimer>
#include <QMessageBox>
#include <mqttcommunication.h>
#include "global.h"

#include "parsemessageinfo.h"

CountDownDialog::CountDownDialog(int UVTimeRemaining, int ventilationTimeRemaining, QWidget *parent)
    : QDialog(parent), ui(new Ui::CountDownDialog), m_uvTimeRemaining(UVTimeRemaining), m_ventilationTimeRemaining(ventilationTimeRemaining)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);

    // 创建紫外照射定时器
    if(m_uvTimeRemaining > 0)
    {
        m_uvTimer = new QTimer(this);
        connect(m_uvTimer, &QTimer::timeout, this, &CountDownDialog::updateUVTime);
        QString execStr = ParseInstance.createUVControlStr(1,UV::Cavity1|UV::Cavity2|UV::Cavity3);
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_UVLIGHT,execStr.toUtf8());
        QString uvTimeText = QString("紫外照射剩余时间：%1 min").arg(m_uvTimeRemaining);
        ui->uvTimeLabel->setText(uvTimeText);
        // 启动定时器
        m_uvTimer->start(60000); // 1分钟触发一次
    }


    if(m_ventilationTimeRemaining>0)
    {
        QString ventilationTimeText = QString("换气剩余时间：%1 min").arg(m_ventilationTimeRemaining);
        ui->ventilationTimeLabel->setText(ventilationTimeText);

        // 创建换气定时器
        m_ventilationTimer = new QTimer(this);
        connect(m_ventilationTimer, &QTimer::timeout, this, &CountDownDialog::updateVentilationTime);
        // 调用接口开始换气操作
        QString param("{\"control\":1, \"mode\": 0 }");
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_CLEANCHAMBER,param.toUtf8());
        m_ventilationTimer->start(60000); // 1分钟触发一次
    }
}

CountDownDialog::~CountDownDialog()
{
    delete ui;
}

void CountDownDialog::updateUVTime()
{
    m_uvTimeRemaining--;

    // 更新紫外照射倒计时时间
    QString uvTimeText = QString("紫外照射剩余时间：%1 min").arg(m_uvTimeRemaining);
    ui->uvTimeLabel->setText(uvTimeText);

    if (m_uvTimeRemaining <= 0)
    {
        m_uvTimer->stop();

        // 调用接口停止紫外照射操作
        QString execStr = ParseInstance.createUVControlStr(0,UV::Cavity1|UV::Cavity2|UV::Cavity3);
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_UVLIGHT,execStr.toUtf8());

        checkShutdownOrRestart();
    }
}

void CountDownDialog::updateVentilationTime()
{
    m_ventilationTimeRemaining--;

    // 更新换气倒计时时间
    QString ventilationTimeText = QString("换气剩余时间：%1 min").arg(m_ventilationTimeRemaining);
    ui->ventilationTimeLabel->setText(ventilationTimeText);

    if (m_ventilationTimeRemaining <= 0)
    {
        m_ventilationTimer->stop();

        // 调用接口停止换气操作
        QString param("{\"control\":0, \"mode\": 0 }");
        MqttCommunication::instance().publishMessage(MACHINE_CONTROL_CLEANCHAMBER,param.toUtf8());

        checkShutdownOrRestart();
    }
}

void CountDownDialog::checkShutdownOrRestart()
{
    if (m_ventilationTimeRemaining<=0 && m_uvTimeRemaining<=0)
    {
        accept(); // 关闭对话框
    }
}
