#include "arrowlineitem.h"

#include <cmath>
#include <QGuiApplication>
#include <QCursor>
#include <QDebug>
#include <QtMath>

ArrowLineItem::ArrowLineItem(const QPointF& start, const QPointF& end, QGraphicsItem* parent)
    : QGraphicsItem(parent), m_start(start), m_end(end)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
}

QRectF ArrowLineItem::boundingRect() const
{
    const double arrowSize = 10;
    const double penWidth = 1.0;
    const double extra = (penWidth + arrowSize) * qSqrt(2.0);

    QRectF rect = QRectF(m_start, m_end).normalized();
    rect.adjust(-extra, -extra, extra, extra);

    return rect;
}

void ArrowLineItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    // 绘制线
    QLineF line(m_start, m_end);
    painter->setBrush(Qt::white);
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::white, 2));
    painter->drawLine(line);

    // 绘制箭头头部
    const double arrowSize = 10;
    double angle = std::atan2(-line.dy(), line.dx());

    QPointF arrowP1 = m_end + QPointF(sin(angle - M_PI / 3) * arrowSize, cos(angle - M_PI / 3) * arrowSize);
    QPointF arrowP2 = m_end + QPointF(sin(angle - M_PI + M_PI / 3) * arrowSize, cos(angle - M_PI + M_PI / 3) * arrowSize);

    QPolygonF arrowHead;
    arrowHead << m_end << arrowP1 << arrowP2;

    painter->drawPolygon(arrowHead);

}
