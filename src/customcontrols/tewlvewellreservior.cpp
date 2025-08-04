#include "tewlvewellreservior.h"
#include "ui_tewlvewellreservior.h"
#include "tewlvewellreservioritem.h"
#include "application.h"
#include "table/consumetable.h"

#include <QHBoxLayout>
#include <QPaintEvent>
#include <QPainter>
#include <QStackedLayout>
#include <publicwidget.h>

const QColor TEXT_COLOR = QColor("#D7D7D7");
const QColor LINE_COLOR_DISABLE = QColor("gray");
const int TOTAL_CELL = 96;


TewlveWellReservior::TewlveWellReservior(WellInfo info, QWidget *parent) :
    polygonWidget(info.pos, parent),
    ui(new Ui::TewlveWellReservior), m_info(info)
{
    ui->setupUi(this);
    init();
    setDirection(Non_Direction);
}

TewlveWellReservior::~TewlveWellReservior()
{
    delete ui;
}

void TewlveWellReservior::clearItems()
{
    QLayoutItem *child;
    while ((child = m_contentLayout->takeAt(0)) != 0) {
        if(QWidget* widget = child->widget())
        {
            delete widget;
        }

        delete child;
    }
}

void TewlveWellReservior::createItems(int quanlity)
{
    if(m_numberWidget)
    {
        m_numberLayout = new QHBoxLayout();
        m_numberLayout->setSpacing(3);
        m_numberLayout->setAlignment(Qt::AlignVCenter);
        m_numberLayout->setContentsMargins(6, 0, 0, 0);
        m_numberWidget->setLayout(m_numberLayout);
    }

    for(int i = 0 ; i < quanlity ; i++)
    {
        TewlveWellReserviorItem* item = new TewlveWellReserviorItem();
        m_contentLayout->addWidget(item);

        if(m_numberWidget && m_numberLayout)
        {
            QLabel* lab = new QLabel(QString::number(i + 1));
            m_numberLayout->addWidget(lab,0,Qt::AlignCenter);
        }
    }
    m_info.quantity = quanlity;
}

void TewlveWellReservior::panintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    if(m_info.quantity == 0)
        return;

    int perWidth = width() / m_info.quantity;
    QPainter painter(this);
    QPen pen;
    pen.setColor(LINE_COLOR_DISABLE);
    pen.setWidth(1);
    painter.setPen(pen);

    for (int i =1; i < m_info.quantity; i++)
    {
        QPoint StartPoint(i*perWidth,0);
        QPoint LastPoint(i*perWidth,height()-0);
        painter.drawLine(StartPoint,LastPoint);
    }
}

void TewlveWellReservior::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    Q_EMIT sizeChanged();
}

void TewlveWellReservior::onClearBoard(GlobalData::EnumPosType pos)
{
    if(pos != m_info.pos) return;
    clearItems();
    m_stoVector.clear();
}

void TewlveWellReservior::initConsumeState(GlobalData::EnumPosType pos, Stock sto)
{
    if(pos != m_info.pos || m_info.quantity == 0)
        return;

    for(const Point &point : sto.places)
    {
        if(TewlveWellReserviorItem* item  = qobject_cast<TewlveWellReserviorItem*>(m_contentLayout->itemAt(point.col - 1)->widget()))
        {
            item->setState(Status::Circle_Liquid);

            if(m_info.isChangeColor)
            {
                QColor materialsColor = parseHexColor(sto.color);
                item->setColor(materialsColor);
            }
        }
    }
}

void TewlveWellReservior::onUpdateState(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(pos != m_info.pos || m_info.quantity == 0)
    {
        return;
    }

    int cellNumofOneCol = TOTAL_CELL / m_info.quantity;

    for (unsigned int i = 0; i < (info.size / cellNumofOneCol); i++)
    {
        QLayoutItem* layoutItem = m_contentLayout->itemAt(info.index + i - 1);
        if (!layoutItem)
        {
            return;
        }

        TewlveWellReserviorItem* item = qobject_cast<TewlveWellReserviorItem*>(layoutItem->widget());
        if (item)
        {
            item->setState(info.state);
        }
        else
        {
            return;
        }
    }
}

QColor TewlveWellReservior::parseHexColor(const QString &hexColor)
{
    if(hexColor.length() != 9 || !hexColor.startsWith('#'))
    {
        qDebug() << "无效颜色：" << hexColor;
        return QColor();
    }

    QString color = hexColor.mid(1, 6);  // 获取颜色值
    QString alpha = hexColor.right(2);   // 获取透明度值

    bool ok;
    int alphaValue = alpha.toInt(&ok, 16);
    if (!ok)
    {
        qDebug() << "无效颜色：" << hexColor;
        return QColor(); // 如果转换失败，则返回无效颜色
    }

    QColor qcolor("#" + color);
    qcolor.setAlpha(alphaValue);

    return qcolor;
}

void TewlveWellReservior::init()
{
    if(m_info.isShowNumber)
        initNumberWidgetLayout();
    else
        initWidgetLayout();

    onClearBoard(static_cast<GlobalData::EnumPosType>(m_info.pos));
    initconnect();
    initConsume();
}

void TewlveWellReservior::initWidgetLayout()
{
    QStackedLayout* stack = new QStackedLayout();
    //主页面布局
    m_mainLayout = new QVBoxLayout();

    //n道槽页面及布局
    QWidget* wgt = new QWidget();
    m_contentLayout = new QHBoxLayout();
    m_contentLayout->setSpacing(3);
    m_contentLayout->setContentsMargins(0,0,0,0);
    wgt->setLayout(m_contentLayout);

    m_mainLayout->addWidget(wgt);

    //主页面
    QWidget* contentWidget = new QWidget();
    contentWidget->setLayout(m_mainLayout);
    stack->addWidget(contentWidget);

    setLayout(stack);
    stack->setStackingMode(QStackedLayout::StackAll);
}

void TewlveWellReservior::initNumberWidgetLayout()
{
    QStackedLayout* stack = new QStackedLayout();
    //主页面布局
    m_mainLayout = new QVBoxLayout();

    //n道槽页面及布局
    QWidget* wgt = new QWidget();
    m_contentLayout = new QHBoxLayout();
    m_contentLayout->setSpacing(3);
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    wgt->setLayout(m_contentLayout);

    //数字页面
    m_numberWidget = new QWidget();
    m_numberWidget->setFixedHeight(16);

    //将数字页面和n道槽页面添加进主页面布局
    m_mainLayout->addWidget(m_numberWidget);
    m_mainLayout->addWidget(wgt);

    //主页面
    QWidget* contentWidget = new QWidget();
    contentWidget->setLayout(m_mainLayout);
    stack->addWidget(contentWidget);

    setLayout(stack);
    stack->setStackingMode(QStackedLayout::StackAll);
}

void TewlveWellReservior::initconnect()
{
    connect(hApp->m_sigmanager,&SignalManager::updatePosInfo,this,&TewlveWellReservior::onUpdateState);
    connect(hApp->m_sigmanager,&SignalManager::clearBoard,this,&TewlveWellReservior::onClearBoard);
}

void TewlveWellReservior::initConsume()
{
    createItems(m_info.quantity);

    //画出试剂
    m_stoVector = ConsumeTable::getInstance().getStock(m_info.pos);
    if(m_stoVector.isEmpty())
        return;

    foreach (Stock stock, m_stoVector) {
        initConsumeState(static_cast<GlobalData::EnumPosType>(m_info.pos), stock);
    }
}

void TewlveWellReservior::initLabels(QGridLayout *grid)
{
    for(int i =0; i< m_info.quantity;i++)
    {
        QLabel* lab = new QLabel();
        grid->addWidget(lab,0,i,1,1);
    }
}

QVector<Stock> TewlveWellReservior::getStockQVector(GlobalData::EnumPosType pos)
{
    QVector<Stock> vector;
    if(pos != m_info.pos)
        return vector;
    return m_stoVector;
}
