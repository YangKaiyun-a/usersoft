#include "duplicatedialog.h"
#include "ui_duplicatedialog.h"

#include <QPainter>
#include <QStyleOption>

DuplicateDialog::DuplicateDialog(const QString& msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DuplicateDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    setMsg(msg);
    ui->btnOverAll->setObjectName("blueBtn");
    ui->btnOverOne->setObjectName("blueBtn");
    ui->btnCancel->setObjectName("grayBtn");
}

DuplicateDialog::~DuplicateDialog()
{
    delete ui;
}

void DuplicateDialog::setMsg(const QString &msg)
{
    m_msg = msg;
    ui->labMessage->setText(msg);
}

void DuplicateDialog::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.initFrom(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void DuplicateDialog::on_btnOverAll_clicked()
{
    emit decisionMade(OverWriteAll);
    QDialog::accept();
}

void DuplicateDialog::on_btnOverOne_clicked()
{
    emit decisionMade(OverWriteOne);
    QDialog::accept();
}

void DuplicateDialog::on_btnCancel_clicked()
{
    emit decisionMade(Cancel);
    QDialog::reject();
}
