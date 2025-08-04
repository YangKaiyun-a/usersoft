#include "loadtube48widget1.h"
#include "ui_loadtube48widget1.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "datatablemanager.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <hboardwidget.h>
#include <publicwidget.h>

using namespace GlobalData;

LoadTube48Widget1::LoadTube48Widget1(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTube48Widget1)
{
    ui->setupUi(this);
    init();
}

LoadTube48Widget1::~LoadTube48Widget1()
{
    delete ui;
}

void LoadTube48Widget1::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadTube48Widget1::initConsumeWidget()
{
    QHBoxLayout* hlayout = new QHBoxLayout(this);

    //磁棒磁力架
    QVBoxLayout* vlayout1 = new QVBoxLayout();
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1,PT_CAV1_MA_BAR);
    vlayout1->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);

    //磁环磁力棒1
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2,PT_CAV1_MA_RING_1);
    vlayout1->addWidget(consumeTemplate2);
    hlayout->addLayout(vlayout1);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    //示意图
    QVBoxLayout* vlayout2 = new QVBoxLayout();
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/load48holescavity1.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    vlayout2->addWidget(labPix);

    //加热振荡模块
    LoadConsumeTemplateWidget* consumeTemplate3 = PublicWidget::createConsumeWidget(3,PT_CAV1_HEAT_SHAKER);
    vlayout2->addWidget(consumeTemplate3);
    hlayout->addLayout(vlayout2);
    DataTableInstance.handleTableRow(3, consumeTemplate3, m_table);

    hlayout->addWidget(m_table);

    //调整布局
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate3->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    m_table->setFixedWidth(1.4 * pix.width());

    hlayout->setSpacing(3);
}

void LoadTube48Widget1::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}
