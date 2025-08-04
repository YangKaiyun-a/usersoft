#include "nodelabel.h"

#include <QGraphicsItem>
#include <QVector>
#include <QString>
#include <QGraphicsTextItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPen>
#include <QPainter>

NodeLabel::NodeLabel(GlobalData::Node node, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_node(node)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
}

void NodeLabel::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    QColor color = Qt::white;
    switch (m_state)
    {
        case Normal:
        {
            color = Qt::white;
            break;
        }
        case Pressed:
        case Clicked:
        case Hovered:
        {
            color = Qt::green;
            break;
        }
    }

    QPen pen = QPen(color, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

    painter->setPen(pen);

    // 启用抗锯齿渲染
    painter->setRenderHint(QPainter::Antialiasing);

    // 绘制圆角矩形
    painter->drawRoundedRect(boundingRect(), 10, 10);

    // 启用文本抗锯齿渲染
    painter->setRenderHint(QPainter::TextAntialiasing);

    // 设置文本的字体和大小
    QFont font = painter->font();
    font.setPointSize(10); // 示例字体大小，根据需要调整
    painter->setFont(font);

    // 绘制文本
    painter->drawText(boundingRect(), Qt::AlignCenter, m_node.label);
}

void NodeLabel::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);

    if(m_state == Clicked)
    {
        return;
    }

    m_state = Hovered;
    setCursor(Qt::PointingHandCursor);
    update();
}

void NodeLabel::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);

    if(m_state == Clicked)
    {
        return;
    }

    m_state = Normal;
    update();
}

void NodeLabel::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem::mousePressEvent(event);

    if(m_state == Clicked)
    {
        return;
    }

    m_state = Pressed;
    update();
}

void NodeLabel::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem::mouseReleaseEvent(event);

    if(m_state == Pressed)
    {
        m_state = Clicked;
    }
    else if(m_state == Clicked)
    {
        m_state = Pressed;
    }

    update();
}

QRectF NodeLabel::boundingRect() const
{
    return QRectF(0, 0, 120, 30);
}
