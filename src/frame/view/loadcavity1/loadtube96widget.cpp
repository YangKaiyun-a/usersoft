#include "loadtube96widget.h"
#include "ui_loadtube96widget.h"
#include "customcontrols/loadconsumetemplatewidget.h"
#include "utils/publicwidget.h"
#include <consumetable.h>
#include <hboardwidget.h>
#include <tewlvewellreservior.h>
#include <view/extractreagent1.h>
#include "application.h"
#include "datatablemanager.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>

using namespace GlobalData;

LoadTube96Widget::LoadTube96Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadTube96Widget)
{
    ui->setupUi(this);
    init();
}

LoadTube96Widget::~LoadTube96Widget()
{
    delete ui;
}

void LoadTube96Widget::init()
{
    initTableWidget();
    initConsumeWidget();
}

void LoadTube96Widget::initConsumeWidget()
{
    QHBoxLayout* hlayout = new QHBoxLayout(this);

    //标准板位1
    QVBoxLayout* vlayout1 = new QVBoxLayout();
    LoadConsumeTemplateWidget* consumeTemplate1 = PublicWidget::createConsumeWidget(1,ConvertDataToFrame::convertToBoardNameEnum("标准板位1"));
    vlayout1->addWidget(consumeTemplate1);
    DataTableInstance.handleTableRow(1, consumeTemplate1, m_table);

    //标准板位2
    LoadConsumeTemplateWidget* consumeTemplate2 = PublicWidget::createConsumeWidget(2,ConvertDataToFrame::convertToBoardNameEnum("标准板位2"));
    vlayout1->addWidget(consumeTemplate2);
    hlayout->addLayout(vlayout1);
    DataTableInstance.handleTableRow(2, consumeTemplate2, m_table);

    //示意图
    QVBoxLayout* vlayout2 = new QVBoxLayout();
    QLabel* labPix = new QLabel();
    QPixmap pix(":/res/images/normal/load96holescavity1.png");
    labPix->setPixmap(pix);
    labPix->setAlignment(Qt::AlignHCenter);
    vlayout2->addWidget(labPix);

    //标准板位3
    LoadConsumeTemplateWidget* consumeTemplate3= PublicWidget::createConsumeWidget(3,ConvertDataToFrame::convertToBoardNameEnum("标准板位3"));
    vlayout2->addWidget(consumeTemplate3);
    hlayout->addLayout(vlayout2);
    DataTableInstance.handleTableRow(3, consumeTemplate3, m_table);

    hlayout->addWidget(m_table);

    //调整布局
    consumeTemplate1->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate3->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    consumeTemplate2->setFixedSize(1.2 * pix.width(), 1.1 * pix.height());
    m_table->setFixedWidth(1.4 * pix.width());

    hlayout->setSpacing(3);
}

void LoadTube96Widget::initTableWidget()
{
    if(m_table)
    {
        delete m_table;
        m_table = nullptr;
    }

    m_table = new QTableWidget(this);
    DataTableInstance.initTableWidget(m_table);
}
