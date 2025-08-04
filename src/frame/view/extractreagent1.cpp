#include "extractreagent1.h"
#include "ui_extractreagent1.h"
#include "application.h"

#include <QPainter>
#include <QPainterPath>
#include <QTimer>

const int LINE_SIZE = 12;
const QColor LINE_COLOR_ENABLE = QColor(4,196,247);
const QColor TEXT_COLOR = QColor("#D7D7D7");
const QColor LINE_COLOR_DISABLE = QColor("gray");
const int TIMER_MSEC = 200;

ExtractReagent1::ExtractReagent1(GlobalData::EnumPosType pos,QWidget *parent) :
    polygonWidget(parent),
    ui(new Ui::ExtractReagent1),m_pos(pos)
{
    ui->setupUi(this);
    m_isInit = false;
    m_isTimerState = false;
    m_runPos = No_Running;
    m_timer = new QTimer(this);
    onInitBoard();
    //connect(hApp->m_sigmanager,SIGNAL(initAllBoard()),this,SLOT(onInitBoard()));
    connect(m_timer,SIGNAL(timeout()),this,SLOT(onTimerOut()));
    connect(hApp->m_sigmanager,&SignalManager::updatePosInfo,this,&ExtractReagent1::onUpdatePosInfo);
}

ExtractReagent1::~ExtractReagent1()
{
    delete ui;
}

void ExtractReagent1::onUpdatePosInfo(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(pos != m_pos) return;
//    switch (info.state) {
//    case Status::Circle_Running:
//        //判断属于左边区域还是右边区域
//        if(info.index>-2 && info.index < 5)
//            m_runPos = Left_Running;
//        else if(info.index>3 && info.index <11)
//            m_runPos = Right_Running;
//        m_timer->start(TIMER_MSEC);
//        break;
//    case Status::Circle_Finish:
//        m_runPos = No_Running;
//        m_timer->stop();
//        break;
//    default:
//        qDebug() << "CircleState" << info.state;
//        break;
//    }
//    update();
}

void ExtractReagent1::onInitBoard()
{
    m_isInit = true;
    m_Active = true;
    update();
}

void ExtractReagent1::onTimerOut()
{
    m_isTimerState = !m_isTimerState;
    update();
}

void ExtractReagent1::paintEvent(QPaintEvent *event)
{
    polygonWidget::paintEvent(event);
    if(!m_isInit) return;
    int perWidth = width()/LINE_SIZE;
    QPainter painter(this);
    QPen pen;
    pen.setColor(LINE_COLOR_DISABLE);
    pen.setWidth(1);
    painter.setPen(pen);

    for (int i =1;i<LINE_SIZE;i++) {
        QPoint StartPoint(i*perWidth,m_Margin);
        QPoint LastPoint(i*perWidth,height()-m_Margin);
        if(LINE_SIZE/2 == i)
        {
            m_middleWidth = i*perWidth;
            painter.save();
            pen.setColor(LINE_COLOR_ENABLE);
            painter.setPen(pen);
            painter.drawLine(StartPoint,LastPoint);
            painter.restore();
            continue;
        }
        painter.drawLine(StartPoint,LastPoint);
    }

    pen.setColor(TEXT_COLOR);
    painter.setPen(pen);

    QRect leftRect = rect();
    leftRect.setY(leftRect.y()+10);
    leftRect.setX(leftRect.x()+5);
    leftRect.setWidth(width()/2 - 10);
    leftRect.setHeight(height()-20);
    painter.drawText(leftRect,Qt::TextWrapAnywhere|Qt::AlignHCenter,"MPWG");

    QRect rightRect = rect();
    rightRect.setY(rightRect.y()+10);
    rightRect.setX(rightRect.x()+ 5 + leftRect.width());
    rightRect.setWidth(width()/2 - 10);
    rightRect.setHeight(height()-20);
    painter.drawText(rightRect,Qt::TextWrapAnywhere|Qt::AlignHCenter,"MGDF");

    if(Left_Running == m_runPos)
    {
        painter.save();
        QPainterPath pathBoard;
        QPolygonF pointsBoard;
        pointsBoard.append(QPointF(m_gapSize+m_Margin,m_Margin));
        pointsBoard.append(QPointF(m_middleWidth,m_Margin));
        pointsBoard.append(QPointF(m_middleWidth,height()-m_Margin));
        pointsBoard.append(QPointF(m_Margin,height()-m_Margin));
        pointsBoard.append(QPointF(m_Margin,m_gapSize+m_Margin));
        pointsBoard.append(QPointF(m_gapSize+m_Margin,m_Margin));
        pathBoard.addPolygon(pointsBoard);
        QColor borderColor;
        if(m_isTimerState)
            borderColor = ACTIVE_COLOR;
        else
            borderColor = RUNING_COLOR;
        pen.setWidth(m_Margin);
        pen.setColor(borderColor);
        painter.setPen(pen);
        painter.drawPath(pathBoard);
//        if(m_isTimerState)
//            painter.fillPath(pathBoard, QBrush(ACTIVE_COLOR));
//        else
//            painter.fillPath(pathBoard, QBrush(BACKGROUND_COLOR));
        painter.restore();
    }else if(Right_Running == m_runPos)
    {
        painter.save();
        QRect rightRunRect(m_middleWidth,m_Margin,width()-m_middleWidth,height()-m_Margin);
        QColor borderColor;
        if(m_isTimerState)
            borderColor = ACTIVE_COLOR;
        else
            borderColor = BACKGROUND_COLOR;
        pen.setWidth(m_Margin);
        pen.setColor(borderColor);
        painter.setPen(pen);
        painter.drawRect(rightRunRect);
        painter.restore();
    }
}
