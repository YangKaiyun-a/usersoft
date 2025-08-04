#include "origincoldcirclelabel.h"
#include "application.h"
#include "utils/publicwidget.h"
#include "origincoldcirclelabel.h"
#include "data/convertdatatoframe.h"
#include "table/consumetable.h"

#include <QPainter>
#include <QDebug>

using namespace Status;

OriginColdCircleLabel::OriginColdCircleLabel(OriginCircleInfo info, QWidget *parent)
    : QLabel(parent),m_info(info)
{
    m_state = Circle_Empty;
    m_color = PublicWidget::getColor(m_state);
    if(0 != m_info.diameter)
        setFixedSize(m_info.diameter,m_info.diameter);
    setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    setAlignment(Qt::AlignCenter);
    setWordWrap(true);
}

void OriginColdCircleLabel::initConsume()
{
    initConsumeState(static_cast<GlobalData::EnumPosType>(m_info.pos), m_stock);
}

void OriginColdCircleLabel::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing,true);//反锯齿
    painter.setPen(Qt::NoPen);

    QBrush brush = QBrush(m_color);
    painter.setBrush(brush);

   // m_diameter = 13;
    qreal radius;
    if(0 == m_info.diameter)
    {
        radius = width()>height()?height():width();
    }
    else
    {
        radius = m_info.diameter;
    }
    painter.drawEllipse(QPointF(this->width()/2, this->height()/2),radius/2, radius/2);
    return QLabel::paintEvent(event);
}


void OriginColdCircleLabel::setText(const QString &newText)
{
    QLabel::setText(newText);
    update();
}

int OriginColdCircleLabel::getDiameter() const
{
    return m_info.diameter;
}

void OriginColdCircleLabel::setDiameter(int diameter)
{
    m_info.diameter = diameter;
}

int OriginColdCircleLabel::getState() const
{
    return m_state;
}

void OriginColdCircleLabel::setState(const int &value)
{
    m_state = value;
    m_color = PublicWidget::getColor(m_state);
    update();
}

void OriginColdCircleLabel::setColor(const QColor &newColor)
{
    m_color = newColor;
    update();
}

void OriginColdCircleLabel::initConsumeState(GlobalData::EnumPosType pos, Stock sto)
{
    if(pos != m_info.pos) return;

    //将自己变为液体颜色
    setState(Circle_Liquid);

    //改变试剂颜色
    if(m_info.isChangeColor)
    {
        QColor materialsColor = parseHexColor(sto.color);
        setColor(materialsColor);
    }

    update();
}

void OriginColdCircleLabel::setStock(const Stock &stock)
{
    m_stock = stock;
    initConsume();
}

void OriginColdCircleLabel::setWorkStation(const WorkStation &station)
{
    m_station = station;
}

QColor OriginColdCircleLabel::parseHexColor(const QString &hexColor)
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

Stock OriginColdCircleLabel::getStock() const
{
    return m_stock;
}
