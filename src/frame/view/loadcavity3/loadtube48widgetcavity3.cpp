#include "loadtube48widgetcavity3.h"
#include "ui_loadtube48widgetcavity3.h"
#include "datatablemanager.h"

#include <QHBoxLayout>
#include <QLabel>
#include <loadconsumetemplatewidget.h>
#include <publicwidget.h>

using namespace GlobalData;

LoadTube48WidgetCavity3::LoadTube48WidgetCavity3(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTube48WidgetCavity3)
{
    ui->setupUi(this);
    init();
}

LoadTube48WidgetCavity3::~LoadTube48WidgetCavity3()
{
    delete ui;
}

void LoadTube48WidgetCavity3::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadTube48WidgetCavity3::initConsumeWidget()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    //添加示例图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/load48holescavity3.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    mainLayout->addWidget(labPix);

    //添加PCR板
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, GlobalData::PT_CAV3_PCR_BOARD_6);
    mainLayout->addWidget(consumeTemplate1, 0, Qt::AlignTop);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);

    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, GlobalData::PT_CAV3_PCR_BOARD_7);
    mainLayout->addWidget(consumeTemplate2, 0, Qt::AlignTop);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    mainLayout->addWidget(m_table);

    //调整布局
    consumeTemplate1->setFixedSize(1.3 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.3 * pix.width(), 1.1 * pix.height());
}

void LoadTube48WidgetCavity3::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}
