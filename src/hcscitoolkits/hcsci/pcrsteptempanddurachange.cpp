#include "pcrsteptempanddurachange.h"
#include "ui_pcrsteptempanddurachange.h"

Pcrsteptempanddurachange::Pcrsteptempanddurachange(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Pcrsteptempanddurachange)
{
    ui->setupUi(this);

    ui->tempChange->adjustSize();
    ui->duraChange->adjustSize();
    connect(ui->tempChange,SIGNAL(textChanged(QString)),this,SLOT(tempChanged(QString)));
    connect(ui->duraChange,SIGNAL(textChanged(QString)),this,SLOT(duraChanged(QString)));
}

Pcrsteptempanddurachange::~Pcrsteptempanddurachange()
{
    delete ui;
}

void Pcrsteptempanddurachange::tempChanged(QString value)
{
    emit tempChange(value.toDouble());
}
void Pcrsteptempanddurachange::duraChanged(QString value)
{
    emit duraChange(value.toDouble());
}

