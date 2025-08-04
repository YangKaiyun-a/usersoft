#include "loadfirstwidget.h"
#include "ui_loadfirstwidget.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "utils/publicwidget.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>

LoadFirstWidget::LoadFirstWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadFirstWidget)
{
    ui->setupUi(this);
    init();
}

LoadFirstWidget::~LoadFirstWidget()
{
    delete ui;
}

void LoadFirstWidget::init()
{
    initConsumeWidget();
}

void LoadFirstWidget::initConsumeWidget()
{
    //总布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //左侧垂直布局
    QVBoxLayout* leftLayout = new QVBoxLayout();
    //中间垂直布局
    QVBoxLayout* midLayout = new QVBoxLayout();
    //右侧垂直布局
    QVBoxLayout* rightLayout = new QVBoxLayout();

    //Tip盒位4
    LoadConsumeTemplateWidget* consumeTemplate4 = PublicWidget::createConsumeWidget(1,ConvertDataToFrame::convertToBoardNameEnum("Tip盒位4"),Sucker);
    leftLayout->addWidget(consumeTemplate4);
    //Tip盒位3
    LoadConsumeTemplateWidget* consumeTemplate3 = PublicWidget::createConsumeWidget(2,ConvertDataToFrame::convertToBoardNameEnum("Tip盒位3"),Sucker);
    leftLayout->addWidget(consumeTemplate3);

    //Tip盒位2
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(3,ConvertDataToFrame::convertToBoardNameEnum("Tip盒位2"),Sucker);
    midLayout->addWidget(consumeTemplate2);
    //Tip盒位1
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(4,ConvertDataToFrame::convertToBoardNameEnum("Tip盒位1"),Sucker);
    midLayout->addWidget(consumeTemplate1);

    //示意图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/first.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    rightLayout->addWidget(labPix,0,Qt::AlignTop);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(midLayout);
    mainLayout->addLayout(rightLayout);

    //调整板位大小
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate3->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate4->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
}
