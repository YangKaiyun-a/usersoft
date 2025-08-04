#include "loadfifthwidget.h"
#include "ui_loadfifthwidget.h"
#include "datatablemanager.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "utils/publicwidget.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>

LoadFifthWidget::LoadFifthWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadFifthWidget)
{
    ui->setupUi(this);
    init();
}

LoadFifthWidget::~LoadFifthWidget()
{
    delete ui;
}

void LoadFifthWidget::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadFifthWidget::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}

void LoadFifthWidget::initConsumeWidget()
{
    //主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //左侧垂直布局
    QVBoxLayout* leftLayout = new QVBoxLayout();
    //中间垂直布局
    QVBoxLayout* midLayout = new QVBoxLayout();
    //右侧垂直布局
    QVBoxLayout* rightLayout = new QVBoxLayout();

    //标准板位14
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, ConvertDataToFrame::convertToBoardNameEnum("标准板位14"));
    leftLayout->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);
    //振荡模块2
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, ConvertDataToFrame::convertToBoardNameEnum("振荡模块2"));
    leftLayout->addWidget(consumeTemplate2);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    //示意图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/fifth.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    midLayout->addWidget(labPix,0,Qt::AlignTop);
    //振荡模块1
    LoadConsumeTemplateWidget* consumeTemplate3 = PublicWidget::createConsumeWidget(3, ConvertDataToFrame::convertToBoardNameEnum("振荡模块1"));
    midLayout->addWidget(consumeTemplate3);
    DataTableInstance.handleTableRow(3, consumeTemplate3, m_table);

    //利器盒
    LoadConsumeTemplateWidget* consumeTemplate4 = PublicWidget::createConsumeWidget(4, ConvertDataToFrame::convertToBoardNameEnum("利器盒"));
    rightLayout->addWidget(consumeTemplate4);
    //废液槽
    LoadConsumeTemplateWidget* consumeTemplate5 = PublicWidget::createConsumeWidget(5, ConvertDataToFrame::convertToBoardNameEnum("废液槽"));
    rightLayout->addWidget(consumeTemplate5);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(midLayout);
    mainLayout->addLayout(rightLayout);
    mainLayout->addWidget(m_table);

    //调整板位大小
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate3->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate4->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate5->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
}
