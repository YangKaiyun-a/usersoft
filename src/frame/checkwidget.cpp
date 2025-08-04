#include "checkwidget.h"
#include "ui_checkwidget.h"
#include "utils/mqttcommunication.h"
#include "application.h"
#include "define.h"
#include "hcscitoolkits/dialog/messagedialog.h"

#include "QTimer"


CheckWidget::CheckWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CheckWidget)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground);
    init();
}

CheckWidget::~CheckWidget()
{
    delete ui;
}

void CheckWidget::init()
{
    checkCompanyName();

    ui->progressBar->setValue(0);

    connect(&MqttCommunication::instance(),&MqttCommunication::processBarStateChanged,this,&CheckWidget::onHandleprocessBarStateChanged);
    connect(&MqttCommunication::instance(),&MqttCommunication::machineResetResult,this,&CheckWidget::onMachineResetResult);
    connect(MqttCommunication::instance().client(), &QMqttClient::stateChanged, this, &CheckWidget::onStateChanged);


#ifdef QT_DEBUG
    QTimer::singleShot(500,[=](){
        Q_EMIT hApp->m_sigmanager->resetFinish();
    });
#endif
}

void CheckWidget::checkCompanyName()
{
    QString company = hApp->m_setter->sysValue("company","name").toString();
    ui->labJianghan->hide();
    if(company == HCSCI)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
    }
    else if(company == JIANGHAN)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
        ui->labJianghan->show();
    }
}

void CheckWidget::onStateChanged(QMqttClient::ClientState state)
{
    if(state == 0)
    {
        qDebug() << "mqtt还未连接";
    } else if(state == 1){
        qDebug() << "mqtt正在连接";

    } else if(state == 2){

        MqttCommunication::instance().subscribeToTopic(MACHINE_REPORT_MODULE);
        if(m_isFirst)
        {
            MqttCommunication::instance().publishMessage(MACHINE_RESET,"0");
            m_isFirst = false;
        }
    }
}

void CheckWidget::onHandleprocessBarStateChanged(GlobalNetData::ProcessBarState barState)
{
    if(m_isSetRange)
    {
        ui->progressBar->setRange(0, barState.total);
        m_isSetRange = false;
    }

    if(barState.state == 0) {
        ui->laModuleName->setText(barState.module);
        ui->labModuleState->setText("正在复位");
    }
    else
    {
        if(barState.result)
        {
            MessageDialog msg(barState.module + "复位失败！");
            msg.exec();
            return;
        }

        m_Count++;
        ui->laModuleName->setText(barState.module);
        ui->labModuleState->setText("复位完毕");
        ui->progressBar->setValue(m_Count);
        if(m_Count == barState.total) {
            if(!m_isResetFailed)
            {
                QTimer::singleShot(500,[=](){
                    Q_EMIT hApp->m_sigmanager->resetFinish();
                });
            }
            else
            {
                MessageDialog msg("复位失败！");
                msg.exec();
            }
        }
    }
}

void CheckWidget::onMachineResetResult(GlobalNetData::ResetStatus result)
{
    if(result.result == 1)
        m_isResetFailed = true;
}
