#include "pcrcheckwidget.h"
#include "ui_pcrcheckwidget.h"
#include "hcscitoolkits/hcsci/pcrprocess.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/dialog/messagedialog.h"

#include <QVBoxLayout>

PcrCheckWidget::PcrCheckWidget(QString schemeName, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PcrCheckWidget), m_schemeName(schemeName)
{
    ui->setupUi(this);
    init();
}

PcrCheckWidget::~PcrCheckWidget()
{
    delete ui;
}

void PcrCheckWidget::init()
{
    ui->btnBack->setObjectName("grayBtn");

    setWindowFlag(Qt::FramelessWindowHint);
    QVBoxLayout* layout = new QVBoxLayout();
    ui->pcrWidget->setLayout(layout);

    PCRProcess* pcrProcess = new PCRProcess(true);
    pcrProcess->hideTitleWidget();
    layout->addWidget(pcrProcess);
    QString pcrConfig = DBManager::instance()->getPCRStrategy(m_schemeName).scheme;
    if(pcrConfig.isEmpty())
    {
        MessageDialog msg("未找到该PCR方案数据！");
        msg.exec();
        return;
    }
    pcrProcess->setRnmlJson(pcrConfig);
}

void PcrCheckWidget::on_btnBack_clicked()
{
    QDialog::accept();
}
