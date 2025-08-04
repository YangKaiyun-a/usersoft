#include "dashborderwidget.h"
#include "ui_dashborderwidget.h"

#include <QPainter>
#include <QStyleOption>

DashBorderWidget::DashBorderWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DashBorderWidget)
{
    ui->setupUi(this);
    init();
}

DashBorderWidget::~DashBorderWidget()
{
    delete ui;
}

void DashBorderWidget::paintEvent(QPaintEvent *event)
{
   // Q_UNUSED(event);
    QPainter painter(this);
    QStyleOption opt;
    opt.initFrom(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);

    painter.setPen(m_pen);
    QRect rect(m_margin,m_margin,width()-2*m_margin,height()-2*m_margin);
    painter.drawRect(rect);

    if(!m_name.isEmpty())
    {
        QRect nameRect(m_nameToLeft,1,50,m_margin*2);
        painter.save();
        QBrush brush;
        brush.setColor("red");
        painter.setPen(Qt::NoPen);
        painter.setBrush(brush);
        painter.drawRect(nameRect);
        painter.restore();
        painter.drawText(nameRect,Qt::AlignCenter,m_name);
        //painter.restore();
    }
    return QWidget::paintEvent(event);
}

void DashBorderWidget::init()
{
   // m_name = "测试";
    m_margin = 7;
    m_nameToLeft = 20;
}

int DashBorderWidget::nameToLeft() const
{
    return m_nameToLeft;
}

void DashBorderWidget::setNameToLeft(int nameToLeft)
{
    m_nameToLeft = nameToLeft;
}

int DashBorderWidget::margin() const
{
    return m_margin;
}

void DashBorderWidget::setMargin(int margin)
{
    m_margin = margin;
}

QPen DashBorderWidget::pen() const
{
    return m_pen;
}

void DashBorderWidget::setPen(const QPen &pen)
{
    m_pen = pen;
}

QString DashBorderWidget::name() const
{
    return m_name;
}

void DashBorderWidget::setName(const QString &name)
{
    m_name = name;
}
