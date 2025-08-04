#include "worflownamewidget.h"
#include "data/define.h"

#include <QDebug>
#include <QStyle>
#include <QPainter>
#include <QMouseEvent>

WorFlowNameWidget::WorFlowNameWidget(QWidget *parent) : QLabel(parent)
{
    QLabel::setWordWrap(true);
}

void WorFlowNameWidget::setText(const QString &msg)
{
    QString displayedText = msg.left(20) + "...";
    QLabel::setText(displayedText);

    m_msg = msg;

    QLabel::setToolTip(msg);
    QLabel::setStyleSheet("QToolTip {"
                  "   color: white;"
                  "   background-color: black;"
                  "   border: 1px solid white;"
                  "}");
}

void WorFlowNameWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_state = Pressed;
        update();
        emit workflowNameClicked();
    }
}

void WorFlowNameWidget::enterEvent(QEvent *event)
{
    Q_UNUSED(event);

    m_state = Hovered;
    update();
}

void WorFlowNameWidget::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);

    m_state = Normal;
    update();
}

void WorFlowNameWidget::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);

    m_state = Normal;
    update();
}

void WorFlowNameWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    switch (m_state)
    {
        case Normal:
        {
            painter.fillRect(rect(), QColor("#556A6A"));
            break;
        }
        case Pressed:
        {
            painter.fillRect(rect(), Qt::darkGray);
            break;
        }
        case Hovered:
        {
            painter.fillRect(rect(), QColor("#A0A0A0"));
            break;
        }
    }

    // 绘制文本
    painter.setPen(Qt::white);
    painter.drawText(rect(), Qt::AlignCenter, m_msg);
}

QString WorFlowNameWidget::msg() const
{
    return m_msg;
}
