#include "choiceschemewidget.h"
#include "ui_choiceschemewidget.h"

ChoiceSchemeWidget::ChoiceSchemeWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChoiceSchemeWidget)
{
    ui->setupUi(this);
}

ChoiceSchemeWidget::~ChoiceSchemeWidget()
{
    delete ui;
}
