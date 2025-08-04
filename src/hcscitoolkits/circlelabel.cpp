#include "circlelabel.h"
#include "publicwidget.h"

#include <QPainter>
#include <QDebug>

using namespace Status;

CircleLabel::CircleLabel(int CircleSize,const QString& text,QWidget *parent)
    :QLabel(parent),m_text(text)
{
    m_state = Circle_Empty;
    m_diameter = CircleSize;
    m_color = PublicWidget::getColor(m_state);
    if(0 != m_diameter)
        setFixedSize(m_diameter,m_diameter);
    setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    setAlignment(Qt::AlignCenter);
    setWordWrap(true);
}

CircleLabel::CircleLabel(QWidget *parent)
    :QLabel(parent)
{
    m_state = Circle_Empty;
    m_diameter = 0;
    m_color = PublicWidget::getColor(m_state);
    setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    setAlignment(Qt::AlignCenter);
    setWordWrap(true);
}

void CircleLabel::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing,true);//反锯齿
    painter.setPen(Qt::NoPen);

    QBrush brush = QBrush(m_color);
    painter.setBrush(brush);

   // m_diameter = 13;
    qreal radius;
    if(0 == m_diameter)
    {
        radius = width()>height()?height():width();
    }
    else
    {
        radius = m_diameter;
    }
    painter.drawEllipse(QPointF(this->width()/2, this->height()/2),radius/2, radius/2);
    return QLabel::paintEvent(event);
}

const QString &CircleLabel::text() const
{
    return m_text;
}

void CircleLabel::setText(const QString &newText)
{
    m_text = newText;
    QLabel::setText(newText);
    update();
}

int CircleLabel::getDiameter() const
{
    return m_diameter;
}

void CircleLabel::setDiameter(int diameter)
{
    m_diameter = diameter;
}

int CircleLabel::getState() const
{
    return m_state;
}

void CircleLabel::setState(const int &value)
{
//    if(m_type == Sucker && m_state == Circle_Finish && value != Circle_Normal)
//        return;
    m_state = value;
    m_color = PublicWidget::getColor(m_state);
    update();
}

void CircleLabel::setColor(const QColor &newColor)
{
    m_color = newColor;
    update();
}
