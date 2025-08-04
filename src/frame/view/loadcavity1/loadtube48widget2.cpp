#include "loadtube48widget2.h"
#include "ui_loadtube48widget2.h"
#include "publicwidget.h"
#include "datatablemanager.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>
#include <QHeaderView>
#include <hboardwidget.h>
#include <loadconsumetemplatewidget.h>
#include <consumetable.h>

using namespace GlobalData;

LoadTube48Widget2::LoadTube48Widget2(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTube48Widget2)
{
    ui->setupUi(this);
    init();
}

LoadTube48Widget2::~LoadTube48Widget2()
{
    delete ui;
}

void LoadTube48Widget2::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadTube48Widget2::initConsumeWidget()
{
    QHBoxLayout* hLayout = new QHBoxLayout(this);
    QVBoxLayout* vLayout = new QVBoxLayout();

    QHBoxLayout* topLayout = new QHBoxLayout();
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/load48holes1cavity1.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    topLayout->addWidget(labPix);

    //八联管冷存位2
    LoadConsumeTemplateWidget* consumeTemplate6 = PublicWidget::createConsumeWidget(6, PT_CAV1_ORIGIN_TUBE8_COLD2);
    topLayout->addWidget(consumeTemplate6);
    DataTableInstance.handleTableRow(6, consumeTemplate6, m_table);

    //添加热封膜
    LoadConsumeTemplateWidget* consumeTemplate7 = PublicWidget::createConsumeWidget(7, PT_CAV1_HEAT_SEAL_MEMBRANE);
    topLayout->addWidget(consumeTemplate7);

    //创建5个PCR板
    QHBoxLayout* bottomLayout = new QHBoxLayout();
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, PT_CAV1_PCR_BOARD_1);
    bottomLayout->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);

    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, PT_CAV1_PCR_BOARD_2);
    bottomLayout->addWidget(consumeTemplate2);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    LoadConsumeTemplateWidget* consumeTemplate3 = PublicWidget::createConsumeWidget(3, PT_CAV1_PCR_BOARD_3);
    bottomLayout->addWidget(consumeTemplate3);
    DataTableInstance.handleTableRow(3, consumeTemplate3, m_table);

    LoadConsumeTemplateWidget* consumeTemplate4 = PublicWidget::createConsumeWidget(4, PT_CAV1_PCR_BOARD_4);
    bottomLayout->addWidget(consumeTemplate4);
    DataTableInstance.handleTableRow(4, consumeTemplate4, m_table);

    LoadConsumeTemplateWidget* consumeTemplate5 = PublicWidget::createConsumeWidget(5, PT_CAV1_PCR_BOARD_5);
    bottomLayout->addWidget(consumeTemplate5);
    DataTableInstance.handleTableRow(5, consumeTemplate5, m_table);

    vLayout->addLayout(topLayout);
    vLayout->addLayout(bottomLayout);
    hLayout->addLayout(vLayout);
    hLayout->addWidget(m_table);

    //调整布局
    for(int i = 0; i < bottomLayout->count(); ++i)
    {
        if(bottomLayout->itemAt(i))
            bottomLayout->itemAt(i)->widget()->setFixedSize(0.6 * pix.width(), pix.height());
    }
    consumeTemplate6->setFixedSize(pix.width(), 1.1 * pix.height());
    consumeTemplate7->setFixedSize(pix.width(), 1.1 * pix.height());
}

void LoadTube48Widget2::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}
