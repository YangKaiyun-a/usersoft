#include "origincoldstorage.h"
#include "ui_origincoldstorage.h"
#include "hcscitoolkits/circlelabelbox.h"
#include "application.h"
#include "utils/publicwidget.h"
#include "origincoldcirclelabel.h"
#include "data/convertdatatoframe.h"

#include <QHBoxLayout>
#include <consumetable.h>

#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>

const int COL_NUM = 3;
const int CIRCLE_NUM = 18;
const QColor BOARD_COLOR = QColor(117,117,117);
const int MARGIN = 4;
const int DEFAULT_CIRCLE_SIZE = 10;
const int NODE_TIMER_MSEC = 300;//流程节点闪烁定时器时间

OriginColdStorage::OriginColdStorage(OriginInfo info, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OriginColdStorage), m_info(info)
{
    ui->setupUi(this);
    init();
}


OriginColdStorage::~OriginColdStorage()
{
//    delete ui;
}

void OriginColdStorage::init()
{
    //主布局
    m_mainGrid = new QGridLayout();
    m_mainGrid->setContentsMargins(6,6,6,6);
    setLayout(m_mainGrid);

    //获取试剂信息和耗材信息
    getConsume();
    initWidgetLayout();

    m_timer = new QTimer();
    m_timer->setInterval(NODE_TIMER_MSEC);
    initConnect();
}

void OriginColdStorage::getConsume()
{
    m_consume = ConsumeTable::getInstance().getConsume(m_info.pos);
}

void OriginColdStorage::initWidgetLayout()
{
    m_posVector.clear();
    m_mapCircle.clear();

    //显示孔位
    QWidget* circleWidget = new QWidget();
    m_circleGrid = new QGridLayout();
    circleWidget->setLayout(m_circleGrid);
    m_circleGrid->setContentsMargins(4,4,4,4);
    createOriginColdLabel();

    m_mainGrid->addWidget(circleWidget,0,0);
}

void OriginColdStorage::createOriginColdLabel()
{
    int row = 0, col = 0;
    clearCircleLabel();

    //创建18个原始管冷存位，无液体则显示空
    for(int i = 0; i < CIRCLE_NUM; ++i)
    {
        OriginCircleInfo info;
        info.pos = ConvertDataToFrame::convertToBoardNameEnum(QString("原始管冷存位#%1").arg(i + 1));
        info.diameter = m_info.CircleSize;
        info.isChangeColor = m_info.isChangeColor;
        OriginColdCircleLabel* lab = new OriginColdCircleLabel(info);
        m_circleGrid->addWidget(lab, row, col, 1, 1);

        if(m_info.isShowNumber)
        {
            lab->setText(QString::number(i + 1));
        }

        //添加试剂
        for(const Stock &stock : m_consume.materials)
        {
            for(const Point &point : stock.places)
            {
                if(point.col - 1 == col && point.row - 1 == row)
                {
                    lab->setStock(stock);
                    break;
                }
            }
        }

        //添加耗材
        for(const WorkStation &station : m_consume.workStations)
        {
            if(station.col - 1 == col && station.row - 1 == row)
            {
                if(lab->getStock().color.isEmpty() && m_info.isShowNumber)
                {
                    lab->setText(tr("空"));
                    lab->setState(Status::Circle_Liquid);
                    break;
                }
            }
        }

        m_mapCircle.insert(info.pos, lab);
        m_posVector << info.pos;
        ++col;
        if(col == COL_NUM)
        {
            col = 0;
            ++row;
        }
    }
}

void OriginColdStorage::clearCircleLabel()
{
    QLayoutItem* child;
    while((child = m_circleGrid->takeAt(0)) != nullptr)
    {
        QWidget* wgt = child->widget();
        if(wgt)
        {
            if(qobject_cast<OriginColdCircleLabel*>(wgt))
                delete wgt;
        }
        delete child;
    }
}

void OriginColdStorage::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::updatePosInfo,this,&OriginColdStorage::onUpdatePosInfo);
    connect(m_timer,&QTimer::timeout,this,&OriginColdStorage::onTimeOut);
}

void OriginColdStorage::onTimeOut()
{
    if(m_mixPos == GlobalData::EnumPosType::PT_NOT_DEFINE)
        return;

    m_controlsec++;

    if(1 == m_controlsec)//第一次亮起节点
    {
        m_mapCircle.value(m_mixPos)->setState(Status::Circle_Running);
    }
    else if(m_controlsec > 1)
    {
        m_mapCircle.value(m_mixPos)->setState(Status::Circle_Liquid);
        m_controlsec =0;
    }
}

void OriginColdStorage::onUpdatePosInfo(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(!m_posVector.contains(pos))
        return;

    //对吹打特殊处理
    if(info.name == "吹打")
    {
        handleLiquidMixStart(pos, info);
        return;
    }

    m_mapCircle.value(pos)->setState(static_cast<Status::CircleState>(info.state));
}

void OriginColdStorage::handleLiquidMixStart(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    m_liquidMixInfo = info;
    m_mixPos = pos;

    //开启计时器，开始闪烁
    if(static_cast<Status::CircleState>(m_liquidMixInfo.state) == Status::Circle_Running)
    {
        if(!m_timer->isActive())
        {
            m_timer->start();
        }
    }
    else
    {
        m_timer->stop();
        //改变颜色
        m_mapCircle.value(pos)->setState(static_cast<Status::CircleState>(m_liquidMixInfo.state));
        m_mixPos = GlobalData::EnumPosType::PT_NOT_DEFINE;
    }
}

void OriginColdStorage::setStates(const QList<QList<Status::CircleState> > &newStates)
{
//    m_states = newStates;
//    for(int col = 0;col < newStates.size();col++)
//    {
//        for(int row = 0;row < 6; row++)
//        {
//            m_circleLabelBox->updateCircleState(row,col,newStates[col][row]);
//        }
//    }
}

void OriginColdStorage::setCircleNames(const QList<QList<QString> > &newCircleNames)
{
//    m_circleNames = newCircleNames;
//    for(int col = 0;col < newCircleNames.size();col++)
//    {
//        for(int row = 0;row < 6; row++)
//        {
//            m_circleLabelBox->updateCircleText(row,col,newCircleNames[col][row]);
//        }
//    }
}

void OriginColdStorage::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(Qt::NoPen);
    //画背景
    QPainterPath path;
    QPolygonF points;
    points.append(QPointF(0,0));
    points.append(QPointF(width(),0));
    //根据不同的缺角画多边形背景

    points.append(QPointF(width(),height()));


    points.append(QPointF(DEFAULT_CIRCLE_SIZE,height()));
    points.append(QPointF(0,height()-DEFAULT_CIRCLE_SIZE));


    points.append(QPointF(0,0));
    path.addPolygon(points);
    painter.drawPath(path);
    painter.fillPath(path, QBrush(BACKGROUND_COLOR));


    QPainterPath pathBoard;
    QPolygonF pointsBoard;
    pointsBoard.append(QPointF(MARGIN,MARGIN));
    pointsBoard.append(QPointF(width()-MARGIN,MARGIN));


    pointsBoard.append(QPointF(width()-MARGIN,height()-MARGIN));


    pointsBoard.append(QPointF(DEFAULT_CIRCLE_SIZE+MARGIN,height()-MARGIN));
    pointsBoard.append(QPointF(MARGIN,height()-DEFAULT_CIRCLE_SIZE-MARGIN));


    pointsBoard.append(QPointF(MARGIN,MARGIN));
    pathBoard.addPolygon(pointsBoard);
    painter.drawPath(pathBoard);
    painter.fillPath(pathBoard, QBrush(BOARD_COLOR));


    QPen pen;
    pen.setWidth(1);
    pen.setColor("#919191");
    pen.setStyle(Qt::DashLine);
    painter.setPen(pen);
    return QWidget::paintEvent(event);
}

QVector<Stock> OriginColdStorage::getStockQVector(GlobalData::EnumPosType pos)
{
    QVector<Stock> vector;
    if(pos != m_info.pos)
        return vector;
    return m_consume.materials;
}
