#ifndef ARROWLINEITEM_H
#define ARROWLINEITEM_H

#include <QGraphicsItem>
#include <QPainter>

class ArrowLineItem : public QGraphicsItem {
public:
    ArrowLineItem(const QPointF& start, const QPointF& end, QGraphicsItem* parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

private:
    QPointF m_start;
    QPointF m_end;
};

#endif // ARROWLINEITEM_H
