#include "navigationwidget.h"
#include "ui_navigationwidget.h"
#include "stepitemwidget.h"

#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>
#include <QDebug>

const int ARROW_SIZE = 20;
const int MARGIN = 30;
const int LEFT_MARGIN = 80;
const int TOP_MARGIN = 10;

const QColor LEFT_COLOR  = QColor(67,67,67);
const QColor RIGHT_COLOR = QColor(127,127,127);
const QSize ITEM_SIZE = QSize(130,70);

NavigationWidget::NavigationWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::NavigationWidget)
{
    ui->setupUi(this);
    m_hlayout = new QHBoxLayout(this);
    m_leftMaring = LEFT_MARGIN;
}

NavigationWidget::~NavigationWidget()
{
    delete ui;
}

void NavigationWidget::setStepNames(const QStringList &steps)
{
    m_stepNames = steps;
    for(int i = 0;i<m_stepNames.size();i++){
        StepItemWidget* item = new StepItemWidget(i,steps.at(i));
        //item->setFixedSize(ITEM_SIZE);
        m_stepItems.append(item);
        m_hlayout->addWidget(item);
    }
    m_hlayout->setContentsMargins(m_leftMaring,TOP_MARGIN,m_leftMaring,TOP_MARGIN);
}

void NavigationWidget::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.initFrom(this);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing );
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);

     // 反走样
     painter.setRenderHint(QPainter::Antialiasing, true);

     // 设置渐变色
     QLinearGradient linear(QPointF(0, 0), QPointF(width(), height()));
     linear.setColorAt(0, LEFT_COLOR);
     linear.setColorAt(1, RIGHT_COLOR);

     // 设置显示模式
     linear.setSpread(QGradient::PadSpread);

     // 设置画笔颜色、宽度
     painter.setPen(Qt::NoPen);

     // 设置画刷填充
     painter.setBrush(linear);

     QPainterPath pathBoard;
     QPolygonF pointsBoard;
     pointsBoard.append(QPointF(MARGIN,MARGIN));
     pointsBoard.append(QPointF(width()-height()/2,MARGIN));
     pointsBoard.append(QPointF(width()-MARGIN,height()/2));
     pointsBoard.append(QPointF(width()-height()/2,height()-MARGIN));
     pointsBoard.append(QPointF(MARGIN,height()-MARGIN));
     pointsBoard.append(QPointF(MARGIN,MARGIN));
     pathBoard.addPolygon(pointsBoard);
     painter.drawPath(pathBoard);
    // painter.fillPath(pathBoard, QBrush(BOARD_COLOR));


     // 绘制椭圆
    // painter.drawRect(QRect(40, 40, 180, 180));
     return QWidget::paintEvent(event);
}

QStringList NavigationWidget::stepNames() const
{
    return m_stepNames;
}

void NavigationWidget::setManyIndex()
{
    for(StepItemWidget* &item : m_stepItems)
    {
        item->setBStatus(true);
    }
}

const QSize &NavigationWidget::itemSize() const
{
    return m_itemSize;
}

void NavigationWidget::setItemSize(const QSize &newItemSize)
{
    m_itemSize = newItemSize;
    m_isAuto = false;
    update();
}

int NavigationWidget::leftMaring() const
{
    return m_leftMaring;
}

void NavigationWidget::setLeftMaring(int newLeftMaring)
{
    m_leftMaring = newLeftMaring;
    m_hlayout->setContentsMargins(m_leftMaring,TOP_MARGIN,m_leftMaring,TOP_MARGIN);
}

int NavigationWidget::currenIndex() const
{
    return m_currentIndex;
}

void NavigationWidget::setCurrentIndex(int newCurrenIndex)
{
    if(m_currentIndex == newCurrenIndex || newCurrenIndex > m_stepItems.size() -1) return;
    if(newCurrenIndex < m_currentIndex)
    {
        StepItemWidget* item = m_stepItems.at(m_currentIndex);
        item->setBStatus(false);
    }else
    {
        StepItemWidget* item = m_stepItems.at(newCurrenIndex);
        item->setBStatus(true);
    }
    m_currentIndex = newCurrenIndex;
}

void NavigationWidget::setNextStep()
{
    if(m_currentIndex == m_stepItems.size() -1) return;
    setCurrentIndex(++m_currentIndex);

}

void NavigationWidget::setPreStep()
{
    if(0 == m_currentIndex) return;
    setCurrentIndex(--m_currentIndex);
}
