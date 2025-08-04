#include "loadtipheadwidget.h"
#include "ui_loadtipheadwidget.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <hboardwidget.h>
#include <publicwidget.h>

LoadTipHeadWidget::LoadTipHeadWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTipHeadWidget)
{
    ui->setupUi(this);
    init();
}

LoadTipHeadWidget::~LoadTipHeadWidget()
{
    delete ui;
}

void LoadTipHeadWidget::init()
{
    QHBoxLayout* hlayout = new QHBoxLayout(this);
    //1000Tip头位
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1,GlobalData::PT_CAV1_1000_TIP,Sucker);
    hlayout->addWidget(consumeTemplate1,0,Qt::AlignTop);

    //示意图
    QVBoxLayout* vlayout = new QVBoxLayout();
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/loadtipheadcavity1.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    vlayout->addWidget(labPix);

    //200Tip头位2
    LoadConsumeTemplateWidget* consumeTemplate3 = PublicWidget::createConsumeWidget(3,GlobalData::PT_CAV1_200_TIP_2,Sucker);
    vlayout->addWidget(consumeTemplate3);
    consumeTemplate3->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    hlayout->addLayout(vlayout);

    //200Tip头位1
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2,GlobalData::PT_CAV1_200_TIP_1,Sucker);
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    hlayout->addWidget(consumeTemplate2,0,Qt::AlignTop);
    hlayout->setSpacing(12);
}
