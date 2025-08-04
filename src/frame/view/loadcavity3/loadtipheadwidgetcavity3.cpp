#include "loadtipheadwidgetcavity3.h"
#include "ui_loadtipheadwidgetcavity3.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <hboardwidget.h>
#include <publicwidget.h>

LoadTipHeadWidgetcavity3::LoadTipHeadWidgetcavity3(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTipHeadWidgetcavity3)
{
    ui->setupUi(this);
    init();
}

LoadTipHeadWidgetcavity3::~LoadTipHeadWidgetcavity3()
{
    delete ui;
}

void LoadTipHeadWidgetcavity3::init()
{
    QHBoxLayout* hlayout = new QHBoxLayout(this);
    //初始化图例
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/loadtipheadcavity3.png");
    labPix->setPixmap(pix);
    labPix->setFixedSize(pix.size());
    hlayout->addWidget(labPix, 0, Qt::AlignTop);

    //初始化200Tip头位3
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1,GlobalData::PT_CAV3_200_TIP_3,Sucker);
    consumeTemplate1->setFixedHeight(pix.height());
    hlayout->addWidget(consumeTemplate1, 0, Qt::AlignTop);

    //调整布局
    consumeTemplate1->setFixedSize(2.5 * pix.width(), pix.height());
    hlayout->setSpacing(2);
}
