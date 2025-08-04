#include "promptdialog.h"
#include "ui_promptdialog.h"

#include <QPainter>
#include <QStyleOption>

PromptDialog::PromptDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PromptDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnConfirm->setObjectName("blueBtn");
    ui->btnCancel->setObjectName("grayBtn");
    ui->btnConfirm->setEnabled(false);

    connect(ui->cbxInformation1, &QCheckBox::stateChanged, this, &PromptDialog::onStateChanged);
    connect(ui->cbxInformation2, &QCheckBox::stateChanged, this, &PromptDialog::onStateChanged);
    connect(ui->cbxInformation3, &QCheckBox::stateChanged, this, &PromptDialog::onStateChanged);
}

PromptDialog::~PromptDialog()
{
    delete ui;
}

void PromptDialog::on_btnConfirm_clicked()
{
    QDialog::accept();
}

void PromptDialog::on_btnCancel_clicked()
{
    QDialog::reject();
}

void PromptDialog::onStateChanged()
{
    if (ui->cbxInformation1->isChecked() && ui->cbxInformation2->isChecked() && ui->cbxInformation3->isChecked())
        ui->btnConfirm->setEnabled(true);
    else
        ui->btnConfirm->setEnabled(false);
}

void PromptDialog::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.initFrom(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}
