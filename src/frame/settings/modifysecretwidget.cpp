#include "modifysecretwidget.h"
#include "ui_modifysecretwidget.h"

ModifySecretWidget::ModifySecretWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ModifySecretWidget)
{
    ui->setupUi(this);
}

ModifySecretWidget::~ModifySecretWidget()
{
    delete ui;
}
