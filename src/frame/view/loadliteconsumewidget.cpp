#include "loadliteconsumewidget.h"
#include "ui_loadliteconsumewidget.h"
#include "application.h"
#include "data/define.h"
#include "utils/mqttcommunication.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "data/parsemessageinfo.h"
#include "table/consumetable.h"
#include "data/convertdatatoframe.h"

#include <QStyle>

LoadLiteConsumeWidget::LoadLiteConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoadLiteConsumeWidget), m_workflowSysParam(workflowSysParam)
{
    ui->setupUi(this);
    init();
}

LoadLiteConsumeWidget::~LoadLiteConsumeWidget()
{
    delete ui;
}

void LoadLiteConsumeWidget::init()
{
    m_spinner = new HSpinner(ui->bottomWidget);
    m_spinner->hide();
    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnMaxOrNormal->setProperty("fullscreen",false);
    CHANGE_BORDER(ui->btnMaxOrNormal);
    ui->btnLast->setObjectName("grayBtn");
    ui->btnNext->setObjectName("blueBtn");

    ui->labIndex->setState(Status::Circle_Blue);
    ui->stackedWidget->setCurrentIndex(0);

    getCavity1TipNum();
    setStepNames(m_workflowSysParam.table1NavagationName);
    initLoadWidget();

#ifdef QT_DEBUG
    ui->btnNext->setEnabled(true);
#else
    ui->btnNext->setEnabled(false);
#endif

    connect(&MqttCommunication::instance(),&MqttCommunication::checkTipStack,this,&LoadLiteConsumeWidget::onHandleCheckTipStackResult);
    connect(&MqttCommunication::instance(), &MqttCommunication::checkPrepareEnv, this, &LoadLiteConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult);
}

void LoadLiteConsumeWidget::initLoadWidget()
{
    int index = 0;
    if(ui->navigationCavity1->stepNames().contains("装载堆栈吸头"))
    {
        m_sucker = new LoadLiteSuckerWidget(m_cavity1TipNum);
        ui->stackedWidget->addWidget(m_sucker);
        m_mapNameToIndex[m_sucker] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载第一列"))
    {
        m_first = new LoadFirstWidget();
        ui->stackedWidget->addWidget(m_first);
        m_mapNameToIndex[m_first] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载第二列"))
    {
        m_second = new LoadSecondWidget();
        ui->stackedWidget->addWidget(m_second);
        m_mapNameToIndex[m_second] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载第三列"))
    {
        m_third = new LoadThirdWidget();
        ui->stackedWidget->addWidget(m_third);
        m_mapNameToIndex[m_third] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载第四列"))
    {
        m_fourth = new LoadFourthWidget();
        ui->stackedWidget->addWidget(m_fourth);
        m_mapNameToIndex[m_fourth] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载第五列"))
    {
        m_fifth = new LoadFifthWidget();
        ui->stackedWidget->addWidget(m_fifth);
        m_mapNameToIndex[m_fifth] = index;
        index++;
    }

    if(ui->stackedWidget->count() > 0)
    {
        ui->stackedWidget->setCurrentIndex(0);
        on_stackedWidget_currentChanged(0);
    }
}

void LoadLiteConsumeWidget::on_btnNext_clicked()
{
    if(ui->stackedWidget->currentWidget() == m_sucker)
    {
        QString str("{\"chamber\":1}");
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
    else if(ui->stackedWidget->currentWidget() == m_fifth)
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

    if(ui->stackedWidget->count() - 1 == ui->stackedWidget->currentIndex())
    {
        accept();
    }
    else
    {
        ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() + 1);
    }

#ifdef QT_DEBUG
    ui->cbxConfirm->setChecked(true);
#else
    ui->cbxConfirm->setChecked(false);
#endif
}

void LoadLiteConsumeWidget::onHandleCheckTipStackResult(GlobalNetData::TipStackStatus tipstack)
{
    m_spinner->stop();
    m_spinner->hide();
    ui->btnNext->setEnabled(true);
    ui->btnLast->setEnabled(true);
    ui->btnNext->setText("下一步");
    if(tipstack.tabelId != 1)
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
    }
    else
    {
        QString message;

        if (!insufficientTipTypes.isEmpty())
        {
            message = insufficientTipTypes.join('/');
            message = message + " Tip头盒不足，请补充";
        }
        MessageDialog dlg(message);
        dlg.exec();
    }
}

QStringList LoadLiteConsumeWidget::checkTipAvailability(const GlobalNetData::TipStackStatus& tipStack)
{
    QStringList result;
    for (const auto& tipState : tipStack.state)
    {
        if(tipState.count < m_cavity1TipNum.value(tipState.channel).tipCapacity && !result.contains(m_cavity1TipNum.value(tipState.channel).tipType))
            result << m_cavity1TipNum.value(tipState.channel).tipType;
    }

    return result;
}

void LoadLiteConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result)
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

bool LoadLiteConsumeWidget::checkChamberStatus(const GlobalNetData::CheckPrepareResult &result, QString &info)
{
    for (const auto& chamberStatus : result.chambers) {
        if(chamberStatus.chamber != Chamber::Cavity1)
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

void LoadLiteConsumeWidget::setStepNames(const QStringList &names)
{
    if(names.size() == 0) return;
    ui->navigationCavity1->setStepNames(names);
}

void LoadLiteConsumeWidget::getCavity1TipNum()
{
    m_cavity1TipNum = ConsumeTable::getInstance().getCavity1TipNum();
}

void LoadLiteConsumeWidget::on_btnLast_clicked()
{
    if(0 == ui->stackedWidget->currentIndex())
    {
        reject();
    }
    else
    {
        ui->stackedWidget->setCurrentIndex(ui->stackedWidget->currentIndex() - 1);
    }
}

void LoadLiteConsumeWidget::on_stackedWidget_currentChanged(int arg1)
{
    if(arg1 == ui->stackedWidget->count() - 1)
    {
        ui->btnNext->setText("完成");
    }
    else
    {
        ui->btnNext->setText("下一步");
    }

    int navIndex = currentIndexOfWidget(ui->stackedWidget->currentWidget());
    ui->navigationCavity1->setCurrentIndex(navIndex);
    ui->labIndex->setText(QString::number(arg1+1));
}

int LoadLiteConsumeWidget::currentIndexOfWidget(QWidget *widget)
{
    return m_mapNameToIndex.value(widget);
}

void LoadLiteConsumeWidget::on_cbxConfirm_stateChanged(int arg1)
{
    if(arg1)
    {
        ui->btnNext->setEnabled(true);
    }
    else
    {
        ui->btnNext->setEnabled(false);
    }
}

