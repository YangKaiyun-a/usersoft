#include "loadwasteliquidwidget.h"
#include "ui_loadwasteliquidwidget.h"
#include "datatablemanager.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "utils/publicwidget.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>


LoadWasteLiquidWidget::LoadWasteLiquidWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadWasteLiquidWidget)
{
    ui->setupUi(this);
    init();
}

LoadWasteLiquidWidget::~LoadWasteLiquidWidget()
{
    delete ui;
}

void LoadWasteLiquidWidget::init()
{
    initConsumeWidget();
}

void LoadWasteLiquidWidget::initConsumeWidget()
{
    //主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //左侧垂直布局
    QVBoxLayout* leftLayout = new QVBoxLayout();
    //右侧垂直布局
    QVBoxLayout* rightLayout = new QVBoxLayout();

    //示意图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/loadwastecavity1.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignRight);
    leftLayout->addWidget(labPix);
    leftLayout->setAlignment(Qt::AlignVCenter);

    //废液槽
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, GlobalData::PT_CAV1_WASTE_LIQUID_SLOT_1);
    rightLayout->addWidget(consumeTemplate1);

    //利器盒
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, GlobalData::PT_CAV1_EDGE_TOOL_BOX_1);
    rightLayout->addWidget(consumeTemplate2);
    rightLayout->setAlignment(Qt::AlignLeft);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    mainLayout->setStretch(0, 1);
    mainLayout->setStretch(1, 1);

    //调整板位大小
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
}
