#include "loadtube96widgetcavity3.h"
#include "ui_loadtube96widgetcavity3.h"
#include "publicwidget.h"
#include "datatablemanager.h"

#include <QHBoxLayout>
#include <QLabel>
#include <hboardwidget.h>
#include <loadconsumetemplatewidget.h>

using namespace GlobalData;

LoadTube96WidgetCavity3::LoadTube96WidgetCavity3(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTube96WidgetCavity3)
{
    ui->setupUi(this);
    init();
}

LoadTube96WidgetCavity3::~LoadTube96WidgetCavity3()
{
    delete ui;
}

/*-----------------------------------------------------------------
* @函数名称         init
* @创建时间         2023-03-31
* @创建人           shuwenzhi
* @函数说明         初始化
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void LoadTube96WidgetCavity3::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadTube96WidgetCavity3::initConsumeWidget()
{
    QHBoxLayout* mainlayout = new QHBoxLayout(this);
    QVBoxLayout* vlayout = new QVBoxLayout();

    //添加示例图
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/load96holescavity3.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    mainlayout->addWidget(labPix);

    //添加两个板子
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1, PT_CAV3_STANDARD_BOARD_4);
    vlayout->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2, PT_CAV3_MA_RING_2);
    vlayout->addWidget(consumeTemplate2);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    mainlayout->addLayout(vlayout);
    mainlayout->addWidget(m_table);

    //调整布局
    consumeTemplate1->setFixedSize(2.5 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(2.5 * pix.width(), 1.1 * pix.height());
}

void LoadTube96WidgetCavity3::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}
