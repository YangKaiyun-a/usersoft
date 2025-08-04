#include "consumewidget.h"
#include "ui_consumewidget.h"

#include <QPainter>
#include <QStyleOption>

ConsumeWidget::ConsumeWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ConsumeWidget)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::Popup);
    setObjectName("contentWidget");
}

ConsumeWidget::~ConsumeWidget()
{
    delete ui;
}

int ConsumeWidget::get1000uLTip()
{
    return ui->spin1000uLTip->value();
}

int ConsumeWidget::get200uLTip()
{
    return ui->spin200uLTip->value();
}

int ConsumeWidget::getPCR()
{
    return ui->spinPCR->value();
}

int ConsumeWidget::getDeepinHoleBorad()
{
    return ui->spinDeepinHoleBorad->value();
}

void ConsumeWidget::setEnabled(bool b)
{
    ui->spin1000uLTip->setEnabled(b);
    ui->spin200uLTip->setEnabled(b);
    ui->spinPCR->setEnabled(b);
    ui->spinDeepinHoleBorad->setEnabled(b);
}

void ConsumeWidget::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
    return QWidget::paintEvent(event);
}
