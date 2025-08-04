#include "polygonwidget.h"
#include "ui_polygonwidget.h"
#include "application.h"
#include "effect/twinkleeffect.h"
#include "global.h"
#include "convertdatatoframe.h"

#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>
#include <QTimer>
#include <QDebug>

const QColor BOARD_COLOR = QColor(117,117,117);
const int MARGIN = 4;
const int DEFAULT_CIRCLE_SIZE = 10;

polygonWidget::polygonWidget(GlobalData::EnumPosType pos, QString name, QWidget *parent)
    : QWidget(parent),
    ui(new Ui::polygonWidget), m_pos(pos)
{
    ui->setupUi(this);
    m_name = name;
    init();
}

polygonWidget::polygonWidget(GlobalData::EnumPosType pos, QWidget *parent):
    QWidget(parent),
    ui(new Ui::polygonWidget), m_pos(pos)
{
    ui->setupUi(this);
}

polygonWidget::polygonWidget(QWidget *parent):
    QWidget(parent),
    ui(new Ui::polygonWidget)
{
    ui->setupUi(this);
}

polygonWidget::~polygonWidget()
{
    delete ui;
}

void polygonWidget::init()
{
    m_Active = false;
    m_gapSize = DEFAULT_CIRCLE_SIZE;
    m_Margin = MARGIN;
    connect(hApp->m_sigmanager,&SignalManager::transferBorad,this,&polygonWidget::onTransportBoard);
    connect(hApp->m_sigmanager,&SignalManager::dragBoxCircleStates,this,&polygonWidget::onDragBoxCircleStates);
    connect(hApp->m_sigmanager,&SignalManager::updatePolygonBorderColor,this,&polygonWidget::onUpdatePolygonBorderColor);
}

int polygonWidget::direction() const
{
    return m_direction;
}

void polygonWidget::setDirection(int direction)
{
    m_direction = direction;
    update();
}

void polygonWidget::setBorderColor(const QColor &color)
{
    m_borderColor = color;
    update();
}

bool polygonWidget::dash() const
{
    return m_dash;
}

void polygonWidget::setDash(bool dash)
{
    m_dash = dash;
    update();
}

bool polygonWidget::Active() const
{
    return m_Active;
}

void polygonWidget::setActive(bool Active)
{
    m_Active = Active;
    update();
}

QString polygonWidget::name() const
{
    return m_name;
}

void polygonWidget::setName(const QString &name)
{
    m_name = name;
}

void polygonWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    //虚线界面，由于虚线界面只有一层所以单独处理，
    if(m_dash)
    {
        QPen pen;
        pen.setWidth(1);
        pen.setColor(m_borderColor);
        pen.setStyle(Qt::DashLine);
        painter.setPen(pen);
        //画多边形线条
        QPainterPath path;
        QPolygonF points;
        points.append(QPointF(0,0));
        points.append(QPointF(width(),0));
        if(m_direction & Bottom_Right)
        {
            points.append(QPointF(width(),height()-gapSize()));
            points.append(QPointF(width()-gapSize(),height()));
        }else
        {
            points.append(QPointF(width(),height()));
        }
        if(m_direction & Bottom_Left)
        {
            points.append(QPointF(gapSize(),height()));
            points.append(QPointF(0,height()-gapSize()));
        }else
        {
            points.append(QPointF(0,height()));
        }
        points.append(QPointF(0,0));
        path.addPolygon(points);
        painter.drawPath(path);

        painter.drawText(QRect(rect()),Qt::AlignCenter,m_name);
        return;
    }

    painter.setPen(Qt::NoPen);
    //画背景
    QPainterPath path;
    QPolygonF points;
    points.append(QPointF(0,0));
    points.append(QPointF(width(),0));
    //根据不同的缺角画多边形背景
    if(m_direction & Bottom_Right)
    {
        points.append(QPointF(width(),height()-gapSize()));
        points.append(QPointF(width()-gapSize(),height()));
    }else
    {
        points.append(QPointF(width(),height()));
    }
    if(m_direction & Bottom_Left)
    {
        points.append(QPointF(gapSize(),height()));
        points.append(QPointF(0,height()-gapSize()));
    }
    else
    {
        points.append(QPointF(0,height()));
    }
    points.append(QPointF(0,0));
    path.addPolygon(points);
    painter.drawPath(path);
    painter.fillPath(path, QBrush(BACKGROUND_COLOR));

    //画BOARD
    if(!m_dash)
    {
        QPainterPath pathBoard;
        QPolygonF pointsBoard;
        pointsBoard.append(QPointF(MARGIN,MARGIN));
        pointsBoard.append(QPointF(width()-MARGIN,MARGIN));
        if(m_direction & Bottom_Right)
        {
            pointsBoard.append(QPointF(width()-MARGIN,height()-gapSize()-MARGIN));
            pointsBoard.append(QPointF(width()-gapSize()-MARGIN,height()-MARGIN));
        }else
        {
            pointsBoard.append(QPointF(width()-MARGIN,height()-MARGIN));
        }
        if(m_direction & Bottom_Left)
        {
            pointsBoard.append(QPointF(gapSize()+MARGIN,height()-MARGIN));
            pointsBoard.append(QPointF(MARGIN,height()-gapSize()-MARGIN));
        }
        else
        {
            pointsBoard.append(QPointF(MARGIN,height()-MARGIN));
        }
        pointsBoard.append(QPointF(MARGIN,MARGIN));
        pathBoard.addPolygon(pointsBoard);
        painter.drawPath(pathBoard);
        painter.fillPath(pathBoard, QBrush(BOARD_COLOR));
    }

    QPen pen;
    pen.setWidth(1);
    pen.setColor("#919191");
    pen.setStyle(Qt::DashLine);
    painter.setPen(pen);
    painter.drawText(QRect(rect()),Qt::AlignCenter,m_name);
    return QWidget::paintEvent(event);
}

int polygonWidget::gapSize() const
{
    return m_gapSize;
}

void polygonWidget::setGapSize(int gapSize)
{
    m_gapSize = gapSize;
}

void polygonWidget::onDragBoxCircleStates(GlobalData::EnumPosType pos, Status::BoxCircleStates& boxCircleStates)
{
    if(pos != m_pos) return;
    boxCircleStates = m_BoxCircleStates;
    m_BoxCircleStates.clear();
}

void polygonWidget::onTransportBoard(GlobalData::EnumPosType fromPos,GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos)
{
    Q_UNUSED(exTransPos);

    if(toPos != m_pos) return;

    Status::BoxCircleStates boxCircleStates;

    //若本位置为转运位
    if(toPos == ConvertDataToFrame::convertToBoardNameEnum("转运位1") || toPos == ConvertDataToFrame::convertToBoardNameEnum("转运位2") || toPos == ConvertDataToFrame::convertToBoardNameEnum("转运位3"))
    {
        //获取上一个位置的耗材信息，并清空上一个位置的耗材信息
        Q_EMIT hApp->m_sigmanager->dragBoxCircleStates(fromPos,boxCircleStates);

        //获取信息成功，且位置为空
        if(m_BoxCircleStates.size() == 0 && boxCircleStates.size() !=0)
        {
            //替换原有耗材
            m_BoxCircleStates = boxCircleStates;
        }
    }
    else
    {
        //获取上一个位置的耗材信息，并清空上一个位置的耗材信息
        Q_EMIT hApp->m_sigmanager->dragBoxCircleStates(fromPos,boxCircleStates);
        m_BoxCircleStates = boxCircleStates;
    }
}

//高亮/熄灭利器盒、转运位边框
void polygonWidget::onUpdatePolygonBorderColor(GlobalData::EnumPosType pos,bool isLight)
{
    if(m_pos != pos) return;

    QColor borderColor;
    if(isLight)
        borderColor = QColor("#FFFF00");
    else
        borderColor = QColor("#919191");

    if(pos == ConvertDataToFrame::convertToBoardNameEnum("利器盒1") || pos == ConvertDataToFrame::convertToBoardNameEnum("利器盒2"))
        setBorderColor(borderColor);
    else if(pos == ConvertDataToFrame::convertToBoardNameEnum("废液槽1") || pos == ConvertDataToFrame::convertToBoardNameEnum("废液槽2"))
        setBorderColor(borderColor);
    else if(pos == ConvertDataToFrame::convertToBoardNameEnum("转运位1") || pos == ConvertDataToFrame::convertToBoardNameEnum("转运位2") || pos == ConvertDataToFrame::convertToBoardNameEnum("转运位3"))
        setBorderColor(borderColor);
}
