#include "importwaitwidget.h"
#include "ui_importwaitwidget.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "application.h"

ImportWaitWidget::ImportWaitWidget(QString importData, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ImportWaitWidget), m_importData(importData)
{
    ui->setupUi(this);
    init();
}

ImportWaitWidget::~ImportWaitWidget()
{
    delete ui;
}

void ImportWaitWidget::init()
{
    m_mapErrorStage.insert(Status::Import_WorkFlow_Error, "流程导入失败！");
    m_mapErrorStage.insert(Status::Import_ProcessTable_Error, "台面导入失败！");
    m_mapErrorStage.insert(Status::Import_Strategy_Error, "策略导入失败！");
    m_mapErrorStage.insert(Status::Import_PCR_Error, "PCR策略导入失败！");
    m_mapErrorStage.insert(Status::Import_Cancel, "取消导入！");

    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnCancel->setObjectName("grayBtn");
    ui->btnConfirm->setObjectName("blueBtn");

    QStringList steps  = QStringList() << "解析数据" << "导入流程" << "导入台面" << "导入策略" << "导入PCR方案" << "导入完成";
    setStepNames(steps);

    ui->btnConfirm->setEnabled(false);
    ui->btnConfirm->setText("");
    m_spinner = new HSpinner(ui->btnConfirm);
    m_spinner->setGeometry(ui->btnConfirm->geometry());
    m_spinner->show();
    m_spinner->start();

    //上报导入进度
    connect(hApp->m_sigmanager, &SignalManager::finishedImportData, this, &ImportWaitWidget::onFinishedImportData);
    //重名
    connect(hApp->m_sigmanager, &SignalManager::sendDuplicateName, this, &ImportWaitWidget::onHandleDuplicate);

    //启用子线程
    Q_EMIT hApp->m_sigmanager->handleImportData(m_importData);
}

void ImportWaitWidget::setStepNames(const QStringList &names)
{
    if(names.size() == 0) return;
    ui->navigationCavity1->setStepNames(names);
    ui->navigationCavity1->setCurrentIndex(0);
}

//处理导入过程
void ImportWaitWidget::onFinishedImportData(Status::ParsingDataProcess type, Status::ImportType importType)
{
    if(type == Status::ERROR && importType < Status::Import_Ing)
    {
        MessageDialog msg("导入失败！" +  m_mapErrorStage.value(importType));
        msg.exec();
        QDialog::reject();
        return;
    }
    else if(type == Status::FINISH_DONE)
    {
        m_spinner->hide();
        m_spinner->stop();
        ui->btnConfirm->setText("确定");
        ui->btnConfirm->setEnabled(true);
        ui->btnCancel->setEnabled(false);

        //更新装载方案选项、更新方案管理页面
        Q_EMIT hApp->m_sigmanager->updateSchemeItems();
    }

    ui->navigationCavity1->setCurrentIndex(type);
}


void ImportWaitWidget::onHandleDuplicate(const QString &stage, const QString &checkName)
{
    DuplicateDialog dlg(stage + "：" + checkName + "  已存在\n" + "是否覆盖原有方案？");
    connect(&dlg, &DuplicateDialog::decisionMade, this, &ImportWaitWidget::handleUserDecision);
    dlg.exec();
}

//重名弹窗
void ImportWaitWidget::handleUserDecision(DuplicateDialog::UserChoice choice)
{
    switch (choice)
    {
        case DuplicateDialog::OverWriteAll:
            JsonDataAnalyzer::instance()->resumeThread(true);
            break;
        case DuplicateDialog::OverWriteOne:
            JsonDataAnalyzer::instance()->resumeThread(false);
            break;
        case DuplicateDialog::Cancel:
            JsonDataAnalyzer::instance()->cancelImport();
            break;
        default:
            break;
    }
}


void ImportWaitWidget::on_btnConfirm_clicked()
{
    QDialog::accept();
}

void ImportWaitWidget::on_btnCancel_clicked()
{
    OptionDialog dlg("是否确定撤销所有提交？");
    if(dlg.exec() == QDialog::Accepted)
    {
        Q_EMIT hApp->m_sigmanager->cancelImport();
    }

    QDialog::reject();
}
