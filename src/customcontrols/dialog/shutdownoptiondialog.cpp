#include "shutdownoptiondialog.h"
#include "ui_shutdownoptiondialog.h"

ShutDownOptionDialog::ShutDownOptionDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ShutDownOptionDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnCancel->setObjectName("grayBtn");
    ui->btnShutDown->setObjectName("blueBtn");
}

ShutDownOptionDialog::~ShutDownOptionDialog()
{
    delete ui;
}

void ShutDownOptionDialog::on_btnCancel_clicked()
{
    Q_EMIT cancelClicked();
    reject();
}

void ShutDownOptionDialog::on_btnShutDown_clicked()
{
    Q_EMIT shutdownClicked();
    accept();
}
