#include "setschemesample.h"
#include "ui_setschemesample.h"
#include "data/global.h"
#include "account/db/accountmng.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "application.h"
#include "data/define.h"
#include "controller/jsondataanalyzer.h"

#include <QListView>
#include <QIntValidator>


const int BASE_NUMBER = 8;

SetSchemeSample::SetSchemeSample(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SetSchemeSample)
{
    ui->setupUi(this);
    init();
}

SetSchemeSample::~SetSchemeSample()
{
    delete ui;
}

void SetSchemeSample::init()
{
    initWidget();
    initConnect();
}

void SetSchemeSample::initWidget()
{
    ui->btnNextStep->setObjectName("blueBtn2");
    //型检情况只有方案一和方案二
    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        ui->cmbScheme->clear();
        if(isAuthority(AUTHORITY_CHECKADMIN))
        {
            m_exprimentId = GlobalData::CheckExperiment;
            ui->cmbScheme->addItem("方案一");
            ui->cmbScheme->addItem("方案二");
        }
        else
        {
            //获取工作流程中文名
            QStringList names = DBManager::instance()->getWorkFlowNames(hApp->m_setter->sysValue("machine", "type").toString(),false);
            ui->cmbScheme->addItems(names);
        }
    });
    ui->cmbScheme->setView(new QListView());
    ui->tipWidget1->setObjectName("tipwidget");
    ui->tipWidget1->hide();
    ui->tipWidget2->setObjectName("tipwidget");
    ui->tipWidget2->hide();
    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void SetSchemeSample::initConnect()
{
    connect(hApp->m_sigmanager, &SignalManager::updateSchemeItems, this, &SetSchemeSample::onUpdateSchemeItems);
}

//更新方案候选列表
void SetSchemeSample::onUpdateSchemeItems()
{
    ui->cmbScheme->clear();
    ui->edtSample->clear();
    QStringList names = DBManager::instance()->getWorkFlowNames(hApp->m_setter->sysValue("machine", "type").toString(),false);
    ui->cmbScheme->addItems(names);
}

int SetSchemeSample::exprimentId() const
{
    return m_exprimentId;
}

void SetSchemeSample::setExprimentId(int exprimentId)
{
    m_exprimentId = exprimentId;
}

void SetSchemeSample::on_btnNextStep_clicked()
{
     Q_EMIT confirm(m_configUI, m_workflowSysparam);
}

void SetSchemeSample::on_edtSample_textChanged(const QString &arg1)
{
    if(arg1.isEmpty())
    {
        ui->tipWidget1->hide();
        ui->btnNextStep->setEnabled(false);
        return;
    }
    ui->btnNextStep->setEnabled(true);
    //设置的样本数非8的倍数，提醒要浪费多少吸头和试剂
    int samples = arg1.toInt();
    int number = samples % BASE_NUMBER;
    if(number != 0)
    {
        QString strTip = QString("提示：样本数非8的倍数，将虚耗%1份的吸头和试剂!").arg(BASE_NUMBER - number);
        ui->labTipMessage1->setText(strTip);
        ui->tipWidget1->show();
    }
    else
    {
        ui->tipWidget1->hide();
    }
}

void SetSchemeSample::on_cmbScheme_currentTextChanged(const QString &arg1)
{
    bool isReady = false;

    //获取主流程
    WorkFlowTableData workflowConfig = DBManager::instance()->getWorkflowConfigBySubCName(arg1);
    //获取台面名称
    m_configUI.tableConfigName = JsonDataAnalyzer::instance()->parseConfig(workflowConfig.subConfig);
    //获取流程名称
    m_configUI.workFlowName = arg1;
    //获取上位机流程json
    m_configUI.sub_ui = workflowConfig.subUi;
    //获取上位机台面json
    m_configUI.table_ui_config = DBManager::instance()->getTableJson(m_configUI.tableConfigName).tableUiConfig;
    //显示通量
    m_configUI.flux = workflowConfig.flux;
    ui->edtSample->setText(QString::number(workflowConfig.flux));
    //获取该流程所需引导页面、运行时间
    QString config = DBManager::instance()->getWorkflowSysParamBySubCName(arg1);

    if(config.isEmpty() || m_configUI.tableConfigName.isEmpty() || m_configUI.sub_ui.isEmpty() || m_configUI.table_ui_config.isEmpty())
    {
        isReady = false;
    }
    else
    {
        m_workflowSysparam = JsonDataAnalyzer::instance()->parseWorkflowSysParam(config);

        //解析标志节点
        m_workflowSysparam.processNames = JsonDataAnalyzer::instance()->parseSignNode(m_configUI.sub_ui.toUtf8());
        m_workflowSysparam.sub_c_name = arg1;

        //Lite只判断腔室1
        if(hApp->m_setter->sysValue("machine","type").toString() == GL01)
        {
            if(m_workflowSysparam.processNames.isEmpty() || m_workflowSysparam.table1NavagationName.isEmpty() || m_workflowSysparam.table3NavagationName.isEmpty())
            {
                isReady = false;
            }
            else
            {
                isReady = true;
            }
        }
        else if(hApp->m_setter->sysValue("machine","type").toString() == GL_Lite)
        {
            if(m_workflowSysparam.processNames.isEmpty() || m_workflowSysparam.table1NavagationName.isEmpty())
            {
                isReady = false;
            }
            else
            {
                isReady = true;
            }
        }

    }

    if(isReady)
    {
        ui->tipWidget2->hide();
        ui->btnNextStep->setEnabled(true);
    }
    else
    {
        ui->tipWidget2->show();
        ui->btnNextStep->setEnabled(false);
    }
}

void SetSchemeSample::on_btnReturnHome_clicked()
{
    Q_EMIT backHome();
}
