#include "pcrsteptempandtime.h"
#include "ui_pcrsteptempandtime.h"

PcrStepTempAndTime::PcrStepTempAndTime(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PcrStepTempAndTime)
{
    ui->setupUi(this);
}

PcrStepTempAndTime::~PcrStepTempAndTime()
{
    delete ui;
}
