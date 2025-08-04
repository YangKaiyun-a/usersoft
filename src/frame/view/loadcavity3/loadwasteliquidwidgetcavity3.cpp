#include "loadwasteliquidwidgetcavity3.h"
#include "ui_loadwasteliquidwidgetcavity3.h"
#include "datatablemanager.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "utils/publicwidget.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>

LoadWasteLiquidWidgetCavity3::LoadWasteLiquidWidgetCavity3(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadWasteLiquidWidgetCavity3)
{
    ui->setupUi(this);
    init();
}

LoadWasteLiquidWidgetCavity3::~LoadWasteLiquidWidgetCavity3()
{
    delete ui;
}

void LoadWasteLiquidWidgetCavity3::init()
{
    initConsumeWidget();
}

void LoadWasteLiquidWidgetCavity3::initConsumeWidget()
{
    //主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //左侧垂直布局
    QVBoxLayout* leftLayout = new QVBoxLayout();
    //右侧垂直布局
    QVBoxLayout* rightLayout = new QVBoxLayout();

    //示意图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/loadwastecavity3.png");
    labPix->setPixmap(pix);
    leftLayout->addWidget(labPix, 0, Qt::AlignHCenter);

    //废液槽
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, GlobalData::PT_CAV1_WASTE_LIQUID_SLOT_1);
    rightLayout->addWidget(consumeTemplate1, 0, Qt::AlignLeft);

    //利器盒
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, GlobalData::PT_CAV1_EDGE_TOOL_BOX_1);
    rightLayout->addWidget(consumeTemplate2, 0, Qt::AlignLeft);
    rightLayout->setAlignment(Qt::AlignVCenter);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    mainLayout->setSpacing(0);

    //调整板位大小
    consumeTemplate1->setFixedSize(2.5 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(2.5 * pix.width(), 1.1 * pix.height());
}

