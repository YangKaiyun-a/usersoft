#include "processstepitem.h"
#include "ui_processstepitem.h"
#include "application.h"

#include <QMouseEvent>
#include <QTimer>
#include <qpainter.h>

const int CIRCLE_SIZE = 30;
const int SPACE = 10;
const int NODE_TIMER_MSEC = 300;//流程节点闪烁定时器时间
ProcessStepItem::ProcessStepItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProcessStepItem)
{
    ui->setupUi(this);
    init();
}

ProcessStepItem::ProcessStepItem(int processIndex, int index, QString text,QWidget *parent)
    :QWidget(parent),m_name(text),m_index(index),m_processIndex(processIndex),
      ui(new Ui::ProcessStepItem)
{
    ui->setupUi(this);
    init();
}

ProcessStepItem::~ProcessStepItem()
{
    if(m_timer != nullptr)
    {
        m_timer = new QTimer();
        m_timer = nullptr;
    }
    delete ui;
}

void ProcessStepItem::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    //绘制圆形
    painter.setPen(Qt::NoPen);
    QColor color =getBrush();
    painter.setBrush(color);
    m_responseRect = QRect((width()-CIRCLE_SIZE)/2,height()/3-CIRCLE_SIZE/2,CIRCLE_SIZE,CIRCLE_SIZE);
    painter.drawEllipse(m_responseRect);

    if(Status::Node_Finish == m_state)
        m_pix.load(":/res/ico/complete1.png");
    else if(Status::Node_Pause == m_state)
        m_pix.load(":/res/ico/suspend.png");
    else
        m_pix = QPixmap();

    painter.drawPixmap(m_responseRect,m_pix);

    //绘制文本
    QRect rectText =rect();
    QPen pen;
    pen.setColor(color);
    painter.setPen(pen);
    rectText.setY(m_responseRect.y() + m_responseRect.height() + SPACE);
    rectText.setHeight(height()-m_responseRect.height());
    painter.drawText(rectText,Qt::AlignTop | Qt::AlignHCenter,m_name);
}

void ProcessStepItem::mousePressEvent(QMouseEvent *event)
{
    if(m_responseRect.contains(event->pos()))
    {
        Q_EMIT pressed(m_index);
        qDebug()<< "点击节点：" << m_index;
    }
}

void ProcessStepItem::onTimeOut()
{
    m_controlsec++;
    if(1 == m_controlsec)//第一次亮起节点
    {
        m_state = Status::Node_Running;
        update();
    }else if(m_controlsec > 2)//等待两次定时器后熄灭节点
    {
        m_state = Status::Node_Active;
        update();
        m_controlsec =0;
    }
}

void ProcessStepItem::onChangeState(int processIndex,int index, Status::NodeState state)
{
    //下发指令不是自己则不用刷新
    if(index != m_index || m_processIndex != processIndex)
    {
        return;
    }
    //状态相同则不用刷新
    if(state != m_state)
    {
        qDebug() << "onChangeState processIndex:" << processIndex << "index" << index << "state" << state;
        if(state == Status::Node_Running)
        {
            if(!m_timer->isActive())
            {
                m_timer->start();
            }
        }
        else
            m_timer->stop();
        m_state = state;
        update();
    }

}

void ProcessStepItem::onReinitPrecessItemState(int index)
{
    if(index != m_processIndex) return;
    m_state = Status::Node_Default;
    update();
}

/*-----------------------------------------------------------------
* @函数名称         getBrush
* @创建时间         2022/03/17
* @创建人           shuwenzhi
* @函数说明         根据不同的状态返回不同的颜色
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
QColor ProcessStepItem::getBrush()
{
    QColor color;
    switch (m_state) {
    case Status::Node_Default:
        color = QColor(qRgb(94,94,94));
        break;
    case Status::Node_Active:
        color = QColor(qRgb(132,132,132));
        break;
    case Status::Node_Pause:
        color = QColor(qRgb(255,200,53));
        break;
    case Status::Node_Error:
        color = QColor(qRgb(255,143,53));
        break;
    case Status::Node_Terminatino:
        color = QColor(qRgb(255,53,53));
        break;
    case Status::Node_Running:
    case Status::Node_Finish:
        color = QColor(qRgb(0,187,187));
        break;
    default:
        qWarning() << "节点类型错误" << m_state;
        break;
    }
    return color;
}

void ProcessStepItem::init()
{
    m_timer = new QTimer();
    m_timer->setInterval(NODE_TIMER_MSEC);
    m_controlsec = 0;
    m_state = Status::Node_Default;
    connect(m_timer,&QTimer::timeout,this,&ProcessStepItem::onTimeOut);
    connect(hApp->m_sigmanager,&SignalManager::updateProcessItemState,this,&ProcessStepItem::onChangeState);
    connect(hApp->m_sigmanager,&SignalManager::reinitPrecessItemState,this,&ProcessStepItem::onReinitPrecessItemState);
    connect(hApp->m_sigmanager,&SignalManager::updateProcessItemName,this,&ProcessStepItem::onChangeName);
}

int ProcessStepItem::getIndex() const
{
    return m_index;
}

void ProcessStepItem::setIndex(int index)
{
    m_index = index;
}

QString ProcessStepItem::name() const
{
    return m_name;
}

void ProcessStepItem::setName(const QString &name)
{
    m_name = name;
    update();
}

Status::NodeState ProcessStepItem::state() const
{
    return m_state;
}

void ProcessStepItem::setState(const Status::NodeState &state)
{
    m_state = state;
}

void ProcessStepItem::onChangeName(int processIndex,int index, QString name)
{
    //下发指令不是自己则不用刷新
    if(index != m_index || m_processIndex != processIndex)
        return;
    m_name = name;
    update();
}
