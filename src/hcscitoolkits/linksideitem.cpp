#include "linksideitem.h"

#include <cmath>
#include <QGuiApplication>
#include <QCursor>
#include <QDebug>
#include <QtMath>

LinkSideItem::LinkSideItem(const QPointF& start, const QPointF& end, QGraphicsItem* parent)
    :  QGraphicsItem(parent), m_start(start), m_end(end)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
}

void LinkSideItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    m_isClicked = !m_isClicked;

    update();

    QGraphicsItem::mousePressEvent(event);
}

void LinkSideItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);

    setCursor(QCursor(Qt::PointingHandCursor));
    update();
}

void LinkSideItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);

    unsetCursor();
    update();
}

QRectF LinkSideItem::boundingRect() const
{
    QPointF circleCenter = (m_start + m_end) / 2;

    return QRectF(circleCenter - QPointF(m_radius, m_radius), QSizeF(2 * m_radius, 2 * m_radius));
}

void LinkSideItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    QString text;

    if(m_isClicked)
    {
        text = "-";
    }
    else
    {
        text = "+";
    }

    for(auto* item : m_childItems)
    {
        item->setVisible(m_isClicked);
    }

    QPointF circleCenter = (m_start + m_end) / 2;
    painter->setPen(Qt::NoPen);
    painter->setBrush(Qt::lightGray);
    painter->drawEllipse(circleCenter, m_radius, m_radius);

    QFont font = painter->font();
    font.setPointSize(20);
    painter->setFont(font);

    QRectF textRect(circleCenter - QPointF(m_radius, m_radius), QSizeF(2 * m_radius, 2 * m_radius));
    painter->setPen(Qt::white);
    painter->drawText(textRect, Qt::AlignCenter, text);
}

void LinkSideItem::addChildItem(QGraphicsItem *item)
{
    m_childItems.append(item);
}

