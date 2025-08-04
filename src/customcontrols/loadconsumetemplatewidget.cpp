#include "loadconsumetemplatewidget.h"
#include "ui_loadconsumetemplatewidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>

LoadConsumeTemplateWidget::LoadConsumeTemplateWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadConsumeTemplateWidget)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground);
    ui->labIndex->setState(Status::Circle_Dark);
}

LoadConsumeTemplateWidget::~LoadConsumeTemplateWidget()
{
    delete ui;
}

int LoadConsumeTemplateWidget::index() const
{
    return m_index;
}

void LoadConsumeTemplateWidget::setIndex(int newIndex)
{
    m_index = newIndex;
    ui->labIndex->setText(QString::number(newIndex));
}

const QString &LoadConsumeTemplateWidget::text() const
{
    return m_text;
}

void LoadConsumeTemplateWidget::setText(const QString &newText)
{
    m_text = newText;
    ui->labText->setText(newText);
}

void LoadConsumeTemplateWidget::addWidget(GlobalData::EnumPosType pos,QWidget *widget)
{
    m_pos = pos;
    m_widget = widget;
    ui->consumeWidget->layout()->addWidget(widget);
}

QWidget* LoadConsumeTemplateWidget::getWidget()
{
    return m_widget;
}

void LoadConsumeTemplateWidget::addLayout(QLayout *layout)
{
    ui->mainVLayout->addLayout(layout);
}

void LoadConsumeTemplateWidget::paintEvent(QPaintEvent *event)
{
    return QWidget::paintEvent(event);
}

GlobalData::EnumPosType LoadConsumeTemplateWidget::getPos() const
{
    return m_pos;
}
