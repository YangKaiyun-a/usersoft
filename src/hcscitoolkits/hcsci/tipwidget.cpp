#include "tipwidget.h"


const QSize ITEM_SIZE = QSize(34,34);
Tipwidget::Tipwidget(QWidget *parent) : QWidget(parent)
{
    m_labIcon = new QLabel(this);
    m_labIcon->setFixedSize(ITEM_SIZE.width(),ITEM_SIZE.height());
    m_labIcon->setAlignment(Qt::AlignCenter);
    QPixmap pix(":/src/assets/drop-down.png");
    m_labIcon->setPixmap(pix);
//    m_layout = new QVBoxLayout(this);
//    m_layout->addWidget(m_labIcon);
//    m_layout->setMargin(0);
//    m_layout->setSpacing(0);
}

void Tipwidget::mousePressEvent(QMouseEvent *event)
{
    Q_EMIT clickedWidget();
}
