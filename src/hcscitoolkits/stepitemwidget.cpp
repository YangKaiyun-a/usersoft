#include "stepitemwidget.h"
#include "ui_stepitemwidget.h"
#include "application.h"

#include <QPainter>
#include <QPainterPath>

const QColor SelectedTop = QColor(0,176,176);
const QColor SelectedBottom = QColor(0,166,166);
const QColor Top = QColor(145,145,145);
const QColor Bottom = QColor(132,132,132);

StepItemWidget::StepItemWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::StepItemWidget)
{
    ui->setupUi(this);
    init();
}

StepItemWidget::StepItemWidget(int index,QString content,QWidget *parent):
    QWidget(parent),
    ui(new Ui::StepItemWidget),m_indexStep(index),m_bottomText(content)
{
    ui->setupUi(this);
    init();
}

StepItemWidget::~StepItemWidget()
{
    delete ui;
}

void StepItemWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);

     // 反走样
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(Qt::NoPen);

    QPainterPath pathtop;
    QPolygonF pointstop;
    pointstop.append(QPointF(0,0));
    pointstop.append(QPointF(width()-height()/3,0));
    pointstop.append(QPointF(width(),height()/2));
    pointstop.append(QPointF(height()/3,height()/2));
    pointstop.append(QPointF(0,0));
    pathtop.addPolygon(pointstop);
    painter.drawPath(pathtop);
    painter.fillPath(pathtop, QBrush(bStatus?SelectedTop:Top));

    painter.save();
    painter.setPen("white");
    QRect rect(0,0,width(),height()/2);
    painter.drawText(rect,Qt::AlignCenter,m_topText);
    painter.restore();

    QPainterPath pathbottom;
    QPolygonF pointsbottom;
    pointsbottom.append(QPointF(height()/3,height()/2));
    pointsbottom.append(QPointF(width(),height()/2));
    pointsbottom.append(QPointF(width()-height()/3,height()));
    pointsbottom.append(QPointF(0,height()));
    pointsbottom.append(QPointF(height()/3,height()/2));
    pathbottom.addPolygon(pointsbottom);
    painter.drawPath(pathbottom);
    painter.fillPath(pathbottom, QBrush(bStatus?SelectedBottom:Bottom));

    painter.save();
    painter.setPen("white");
    QRect rect1(0,height()/2,width(),height()/2);
    painter.drawText(rect1,Qt::AlignCenter,m_bottomText);
    painter.restore();
}

void StepItemWidget::onChangedState(int index, bool state,QString name)
{
    if(state != bStatus)
    {
        bStatus = state;
        update();
    }
}

void StepItemWidget::init()
{
    bStatus = false;
    m_topText = QString("%1").arg(m_indexStep+1,2,10,QLatin1Char('0'));
  //  connect(hApp->m_sigmanager,SIGNAL(updateNavigationItemState(int,bool,QString)),this,SLOT(onChangedState(int,bool,QString)));
}

int StepItemWidget::getIndexStep() const
{
    return m_indexStep;
}

void StepItemWidget::setIndexStep(int indexStep)
{
    m_indexStep = indexStep;
}

QString StepItemWidget::getBottomText() const
{
    return m_bottomText;
}

void StepItemWidget::setBottomText(const QString &bottomText)
{
    m_bottomText = bottomText;
}

QString StepItemWidget::getTopText() const
{
    return m_topText;
}

void StepItemWidget::setTopText(const QString &topText)
{
    m_topText = topText;
}

bool StepItemWidget::getBStatus() const
{
    return bStatus;
}

void StepItemWidget::setBStatus(bool value)
{
    bStatus = value;
    update();
}
