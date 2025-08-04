#include "tewlvewellreservioritem.h"
#include "ui_tewlvewellreservioritem.h"

#include <QPaintEvent>
#include <QPainter>
#include <publicwidget.h>

TewlveWellReserviorItem::TewlveWellReserviorItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TewlveWellReserviorItem)
{
    ui->setupUi(this);
    setState(0);
}

TewlveWellReserviorItem::~TewlveWellReserviorItem()
{
    delete ui;
}

int TewlveWellReserviorItem::state() const
{
    return m_state;
}

void TewlveWellReserviorItem::setState(int newState)
{
    m_state = newState;
    m_color = PublicWidget::getColor(m_state);
    update();
}

void TewlveWellReserviorItem::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing,true);//反锯齿
    painter.setPen(Qt::NoPen);

    painter.fillRect(event->rect(), m_color); // 绘制背景色
    return QWidget::paintEvent(event);
}

void TewlveWellReserviorItem::setColor(const QColor &newColor)
{
    m_color = newColor;
    update();
}
