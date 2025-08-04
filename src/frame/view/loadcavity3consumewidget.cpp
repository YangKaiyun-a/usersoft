#include "loadcavity3consumewidget.h"
#include "ui_loadcavity3consumewidget.h"
#include "data/define.h"
#include "application.h"
#include "loadcavity3/loadsuckerwidgetcavity3.h"
#include "loadcavity3/loadtipheadwidgetcavity3.h"
#include "loadcavity3/loadtube96widgetcavity3.h"
#include "loadcavity3/loadtube48widgetcavity3.h"
#include "data/parsemessageinfo.h"
#include "table/consumetable.h"
#include "data/convertdatatoframe.h"
#include <QStyle>
#include <mqttcommunication.h>

#include <dialog/messagedialog.h>

LoadCavity3ConsumeWidget::LoadCavity3ConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoadCavity3ConsumeWidget), m_workflowSysParam(workflowSysParam)
{
    ui->setupUi(this);
    init();
}

QStringList LoadCavity3ConsumeWidget::checkTipAvailability(const GlobalNetData::TipStackStatus &tipStack)
{
    QStringList result;
    for (const auto& tipState : tipStack.state)
    {
        if(tipState.count < m_cavity3TipNum.value(tipState.channel).tipCapacity && !result.contains(m_cavity3TipNum.value(tipState.channel).tipType))
            result << m_cavity3TipNum.value(tipState.channel).tipType;
    }

    return result;
}

LoadCavity3ConsumeWidget::~LoadCavity3ConsumeWidget()
{
    delete ui;
}

void LoadCavity3ConsumeWidget::setStepNames(const QStringList &names)
{
    if(names.size() == 0) return;
    ui->navigationCavity1->setStepNames(names);
    initLoadWidget();
}

void LoadCavity3ConsumeWidget::onHandleCheckTipStackResult(GlobalNetData::TipStackStatus tipstack)
{
    m_spinner->stop();
    m_spinner->hide();
    ui->btnNext->setEnabled(true);
    ui->btnLast->setEnabled(true);
    ui->btnNext->setText("下一步");
    if(tipstack.tabelId != 3)
        return;

    QStringList insufficientTipTypes = checkTipAvailability(tipstack);
    if(insufficientTipTypes.isEmpty())
    {
        MqttCommunication::instance().unsubscribeToTopic(MACHINE_CHECK_TIPSTACK_RESULT);
        ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() + 1);

#ifdef QT_DEBUG
        ui->cbxConfirm->setChecked(true);
#else
        ui->cbxConfirm->setChecked(false);
#endif
    }else
    {
        QString message;

        if (!insufficientTipTypes.isEmpty()) {
            message = insufficientTipTypes.join('/');
            message = message + " Tip头盒不足，请补充";
        }
        MessageDialog dlg(message);
        dlg.exec();
    }
}

void LoadCavity3ConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result)
{
    m_spinner->stop();
    m_spinner->hide();
    ui->btnNext->setEnabled(true);
    ui->btnLast->setEnabled(true);
    ui->btnNext->setText("下一步");

    QString errmsg;
    if(!checkChamberStatus(result,errmsg))
    {
        MessageDialog msgDlg(errmsg);
        msgDlg.exec();
    }
    else
    {
        MqttCommunication::instance().unsubscribeToTopic(MACHINE_CHECK_PREPARE_RESULT);

        if(ui->stackedWidget->count()-1 == ui->stackedWidget->currentIndex())
            accept();
        else
            ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() + 1);
    }
}

bool LoadCavity3ConsumeWidget::checkChamberStatus(const GlobalNetData::CheckPrepareResult &result, QString &info)
{
    for (const auto& chamberStatus : result.chambers) {
        if(chamberStatus.chamber != Chamber::Cavity3)
            continue;
        for (const auto& moduleState : chamberStatus.modules) {
            if (moduleState.state != 0) {
                info = QString("腔室：%1，模块：%2，状态：%3")
                    .arg(chamberStatus.chamber)
                    .arg(ConvertDataToFrame::translateToCN(moduleState.module))
                    .arg((moduleState.state==1)?"不在位":"超重");
                return false;
            }
        }
    }
    return true;
}

/*-----------------------------------------------------------------
* @函数名称         init
* @创建时间         2023-03-30
* @创建人           shuwenzhi
* @函数说明         初始化
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void LoadCavity3ConsumeWidget::init()
{
    m_spinner = new HSpinner(ui->bottomWidget);
    m_spinner->hide();
    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnMaxOrNormal->setProperty("fullscreen",false);
    CHANGE_BORDER(ui->btnMaxOrNormal);
    ui->btnLast->setObjectName("grayBtn");
    ui->btnNext->setObjectName("blueBtn");

    ui->navigationCavity1->setLeftMaring(20);

    ui->labIndex->setState(Status::Circle_Blue);
    ui->stackedWidget->setCurrentIndex(0);

    getCavity3TipNum();
    setStepNames(m_workflowSysParam.table3NavagationName);

#ifdef QT_DEBUG
    ui->btnNext->setEnabled(true);
#else
    ui->btnNext->setEnabled(false);
#endif
    connect(&MqttCommunication::instance(),&MqttCommunication::checkTipStack,this,&LoadCavity3ConsumeWidget::onHandleCheckTipStackResult);
    connect(&MqttCommunication::instance(), &MqttCommunication::checkPrepareEnv, this, &LoadCavity3ConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult);
}

void LoadCavity3ConsumeWidget::initLoadWidget()
{
    if(ui->navigationCavity1->stepNames().contains("装载堆栈吸头"))
    {
        m_sucker = new LoadSuckerWidgetCavity3(m_cavity3TipNum);
        ui->stackedWidget->addWidget(m_sucker);
    }

    if(ui->navigationCavity1->stepNames().contains("装载台面吸头"))
    {
        m_tipHead = new LoadTipHeadWidgetcavity3();
        ui->stackedWidget->addWidget(m_tipHead);
    }

    if(ui->navigationCavity1->stepNames().contains("装载96孔板位"))
    {
        m_tube96 = new LoadTube96WidgetCavity3();
        ui->stackedWidget->addWidget(m_tube96);
    }

    if(ui->navigationCavity1->stepNames().contains("装载48孔板位"))
    {
        m_tube48 = new LoadTube48WidgetCavity3();
        ui->stackedWidget->addWidget(m_tube48);
    }

    if(ui->navigationCavity1->stepNames().contains("装载废料模块"))
    {
        m_waste = new LoadWasteLiquidWidgetCavity3();
        ui->stackedWidget->addWidget(m_waste);
    }

    if(ui->stackedWidget->count() > 0)
    {
        ui->stackedWidget->setCurrentIndex(0);
        on_stackedWidget_currentChanged(0);
    }
}

void LoadCavity3ConsumeWidget::on_stackedWidget_currentChanged(int arg1)
{
    if(arg1 == ui->stackedWidget->count() - 1)
        ui->btnNext->setText("完成");
    else
        ui->btnNext->setText("下一步");
    //由于装载48孔板有两个页面因此做一个处理
    ui->navigationCavity1->setCurrentIndex(arg1);
    ui->labIndex->setText(QString::number(arg1+1));
}


void LoadCavity3ConsumeWidget::on_btnNext_clicked()
{
    if(m_sucker == ui->stackedWidget->currentWidget())
    {
        QString str("{\"chamber\":3}");
        MqttCommunication::instance().subscribeToTopic(MACHINE_CHECK_TIPSTACK_RESULT);
        MqttCommunication::instance().publishMessage(MACHINE_CHECK_TIPSTACK_REQUEST,str.toUtf8());
        ui->btnNext->setEnabled(false);
        ui->btnLast->setEnabled(false);
        ui->btnNext->setText("");
        m_spinner->setGeometry(ui->btnNext->geometry());
        m_spinner->show();
        m_spinner->start();
        return;
    }
    else if(ui->stackedWidget->currentWidget() == m_waste)
    {
        MqttCommunication::instance().subscribeToTopic(MACHINE_CHECK_PREPARE_RESULT);
        MqttCommunication::instance().publishMessage(MACHINE_CHECK_PREPARE_REQUEST,"");
        ui->btnNext->setEnabled(false);
        ui->btnLast->setEnabled(false);
        ui->btnNext->setText("");
        m_spinner->setGeometry(ui->btnNext->geometry());
        m_spinner->show();
        m_spinner->start();
        return;
    }

    if(ui->stackedWidget->count()-1 == ui->stackedWidget->currentIndex())
    {
        accept();
    }else
        ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() + 1);

#ifdef QT_DEBUG
    ui->cbxConfirm->setChecked(true);
#else
    ui->cbxConfirm->setChecked(false);
#endif
}


void LoadCavity3ConsumeWidget::on_btnLast_clicked()
{
    if(0 == ui->stackedWidget->currentIndex())
    {
        reject();
    }else
    {
        ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() - 1);
    }
}


void LoadCavity3ConsumeWidget::on_cbxConfirm_stateChanged(int arg1)
{
    if(arg1)
        ui->btnNext->setEnabled(true);
    else
        ui->btnNext->setEnabled(false);
}

void LoadCavity3ConsumeWidget::getCavity3TipNum()
{
    m_cavity3TipNum = ConsumeTable::getInstance().getCavity3TipNum();
}
