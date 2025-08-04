#include "loadconsumewidget.h"
#include "ui_loadconsumewidget.h"
#include "data/define.h"
#include "loadcavity1/loadtipheadwidget.h"
#include "loadcavity1/loadsuckerwidget.h"
#include "loadcavity1/loadoriginwidget.h"
#include "loadcavity1/loadtube96widget.h"
#include "loadcavity1/loadtube48widget1.h"
#include "loadcavity1/loadtube48widget2.h"
#include "loadcavity1/loadwasteliquidwidget.h"
#include "utils/mqttcommunication.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "table/consumetable.h"
#include "data/convertdatatoframe.h"

#include <QStyle>

LoadConsumeWidget::LoadConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoadConsumeWidget), m_workflowSysParam(workflowSysParam)
{
    ui->setupUi(this);
    init();
}

LoadConsumeWidget::~LoadConsumeWidget()
{
    delete ui;
}

void LoadConsumeWidget::setStepNames(const QStringList &names)
{
    if(names.size() == 0) return;
    ui->navigationCavity1->setStepNames(names);
}

int LoadConsumeWidget::currentIndexOfWidget(QWidget *widget)
{
    return m_mapNameToIndex.value(widget);
}

void LoadConsumeWidget::onHandleCheckTipStackResult(GlobalNetData::TipStackStatus tipstack)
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
    }else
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

QStringList LoadConsumeWidget::checkTipAvailability(const GlobalNetData::TipStackStatus& tipStack)
{
    QStringList result;
    for (const auto& tipState : tipStack.state)
    {
        if(tipState.count < m_cavity1TipNum.value(tipState.channel).tipCapacity && !result.contains(m_cavity1TipNum.value(tipState.channel).tipType))
            result << m_cavity1TipNum.value(tipState.channel).tipType;
    }

    return result;
}

void LoadConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result)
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

bool LoadConsumeWidget::checkChamberStatus(const GlobalNetData::CheckPrepareResult &result, QString &info)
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

void LoadConsumeWidget::setPrevState()
{
    ui->stackedWidget->setCurrentIndex(ui->stackedWidget->count() - 1);
    ui->navigationCavity1->setManyIndex();
}

void LoadConsumeWidget::on_stackedWidget_currentChanged(int arg1)
{
    if(arg1 == ui->stackedWidget->count() - 1 && m_workflowSysParam.table3NavagationName.isEmpty())
    {
        ui->btnNext->setText("完成");
    }
    else
    {
        ui->btnNext->setText("下一步");
    }

    //由于装载48孔板有两个页面因此做一个处理,利用超出边界不操作特性实现
    int navIndex = currentIndexOfWidget(ui->stackedWidget->currentWidget());
    ui->navigationCavity1->setCurrentIndex(navIndex);
    ui->labIndex->setText(QString::number(arg1+1));
}

void LoadConsumeWidget::on_btnMaxOrNormal_clicked()
{
    bool state = ui->btnMaxOrNormal->property("fullscreen").toBool();
    ui->btnMaxOrNormal->setProperty("fullscreen",!state);
    CHANGE_BORDER(ui->btnMaxOrNormal);
}


void LoadConsumeWidget::on_btnLast_clicked()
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

void LoadConsumeWidget::init()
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

    connect(&MqttCommunication::instance(), &MqttCommunication::checkTipStack, this, &LoadConsumeWidget::onHandleCheckTipStackResult);
    connect(&MqttCommunication::instance(), &MqttCommunication::checkPrepareEnv, this, &LoadConsumeWidget::onHandleCheckWorkFlowPrepareEnvResult);
}

void LoadConsumeWidget::initLoadWidget()
{
    int index = 0;
    if(ui->navigationCavity1->stepNames().contains("装载堆栈吸头"))
    {
        m_sucker = new LoadSuckerWidget(m_cavity1TipNum);
        ui->stackedWidget->addWidget(m_sucker);
        m_mapNameToIndex[m_sucker] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载台面吸头"))
    {
        m_tiphead = new LoadTipHeadWidget();
        ui->stackedWidget->addWidget(m_tiphead);
        m_mapNameToIndex[m_tiphead] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载原始管位"))
    {
        m_origin = new LoadOriginWidget();
        ui->stackedWidget->addWidget(m_origin);
        m_mapNameToIndex[m_origin] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载96孔板位"))
    {
        m_tube96 = new LoadTube96Widget();
        ui->stackedWidget->addWidget(m_tube96);
        m_mapNameToIndex[m_tube96] = index;

        //由于原型图错误 所以命名错误， 实际上是96孔板
        m_tube48_1 = new LoadTube48Widget1();
        ui->stackedWidget->addWidget(m_tube48_1);
        m_mapNameToIndex[m_tube48_1] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载48孔板位"))
    {
        m_tube48_2 = new LoadTube48Widget2();
        ui->stackedWidget->addWidget(m_tube48_2);
        m_mapNameToIndex[m_tube48_2] = index;
        index++;
    }

    if(ui->navigationCavity1->stepNames().contains("装载废料模块"))
    {
        m_waste = new LoadWasteLiquidWidget();
        ui->stackedWidget->addWidget(m_waste);
        m_mapNameToIndex[m_waste] = index;
        index++;
    }

    if(ui->stackedWidget->count() > 0)
    {
        ui->stackedWidget->setCurrentIndex(0);
        on_stackedWidget_currentChanged(0);
    }
}

void LoadConsumeWidget::on_btnNext_clicked()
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


void LoadConsumeWidget::on_cbxConfirm_stateChanged(int arg1)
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

void LoadConsumeWidget::getCavity1TipNum()
{
    m_cavity1TipNum = ConsumeTable::getInstance().getCavity1TipNum();
}
