#ifndef LINKSIDEITEM_H
#define LINKSIDEITEM_H

#include <QGraphicsItem>
#include <QPainter>


class LinkSideItem : public QGraphicsItem
{

public:
    explicit LinkSideItem(const QPointF& start, const QPointF& end, QGraphicsItem* parent = nullptr);

    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    void addChildItem(QGraphicsItem* item);

private:
    QPointF m_start;
    QPointF m_end;
    QList<QGraphicsItem*> m_childItems;
    bool m_isClicked = false;
    const qreal m_radius = 13;
};

#endif // LINKSIDEITEM_H
