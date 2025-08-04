#ifndef NODELABEL_H
#define NODELABEL_H
#include "global.h"

#include <QGraphicsItem>
#include <QVector>
#include <QString>
#include <QGraphicsTextItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPen>
#include <QPainter>

class NodeLabel : public QGraphicsItem
{

public:
    enum Status
    {
        Normal,
        Pressed,
        Clicked,
        Hovered
    };

public:
    explicit NodeLabel(GlobalData::Node node, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

signals:

private:
    GlobalData::Node m_node;
    Status m_state = Normal;
};

#endif // NODELABEL_H
