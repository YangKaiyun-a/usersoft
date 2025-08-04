#include "loadoriginwidget.h"
#include "ui_loadoriginwidget.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"
#include "view/setschemesample.h"
#include "application.h"
#include "datatablemanager.h"
#include "publicwidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <polygonwidget.h>


LoadOriginWidget::LoadOriginWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadOriginWidget)
{
    ui->setupUi(this);
    init();
}

LoadOriginWidget::~LoadOriginWidget()
{
    delete ui;
}

void LoadOriginWidget::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadOriginWidget::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}

void LoadOriginWidget::initConsumeWidget()
{
    //主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //左侧垂直布局
    QVBoxLayout* leftLayout = new QVBoxLayout();
    //中间垂直布局
    QVBoxLayout* midLayout = new QVBoxLayout();
    //右侧垂直布局
    QVBoxLayout* rightLayout = new QVBoxLayout();

    //示意图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/loadorigincavity1.png");
    labPix->setPixmap(pix);
    labPix->setFixedSize(pix.size());
    leftLayout->addWidget(labPix);

    //八联管冷存位1
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, GlobalData::PT_CAV1_ORIGIN_TUBE8_COLD);
    midLayout->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);

    //原始管冷存位
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, GlobalData::PT_CAV1_ORIGIN_TUBE_COLD_GEN);
    midLayout->addWidget(consumeTemplate2);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    rightLayout->addWidget(m_table);

    consumeTemplate1->setFixedSize(pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(pix.width(), 1.1 * pix.height());
    m_table->setFixedWidth(1.4 * pix.width());

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(midLayout);
    mainLayout->addLayout(rightLayout);
}
